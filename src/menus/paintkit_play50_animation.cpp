#include "paintkit_play50_animation.h"
#include "paintkit_play50_resources.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <new>

namespace nr2003::paintkit::play50 {
namespace {

constexpr Word events[] = {0x88d8, 0x88ba, 0x88e7, 0x88e8, 0x88e3, 0x88fe, 0x8905, 0x8908, 0x8909};
constexpr Word animType = 0x4d494e41; // ANIM
constexpr Word stocType = 0x434f5453; // STOC
constexpr Word groupMask = 0xffff0000;
constexpr unsigned maxTracks = 32;
constexpr std::uint16_t waitCommand = 0xffff;

enum TrackKind : std::uint16_t { eventTrack = 1, soundTrack, animationTrack, pictureTrack };

template <typename T>
T read(const std::byte* bytes) noexcept {
    T value;
    std::memcpy(&value, bytes, sizeof(value));
    return value;
}

std::uint16_t readCommand(const std::byte*& stream) noexcept {
    const auto value = read<std::uint16_t>(stream);
    stream += sizeof(value);
    return value;
}

Word address(const void* pointer) noexcept { return reinterpret_cast<Word>(pointer); }

template <typename... Args>
Word send(Dispatch* dispatch, Word id, Args... args) {
    constexpr Word count = sizeof...(Args);
    if constexpr (count == 0) {
        Packet packet{sizeof(Packet), id, 0};
        return dispatch->vtable->send(dispatch, &packet);
    } else {
        struct {
            Packet packet;
            Word arguments[count];
        } call{{sizeof(Packet) + count * sizeof(Word), id, count}, {static_cast<Word>(args)...}};
        return dispatch->vtable->send(dispatch, &call.packet);
    }
}

struct Track {
    Word groupMarker;
    std::uint16_t kind, channel, wait;
    Word current;
    std::uint16_t offsetX, offsetY;
    Word elapsed;
};

struct Animation {
    // 0x10001030. Keep the ANIM stream borrowed for the instance lifetime.
    Animation(const std::byte* anim, const std::byte* stoc, Word count,
              Word id, Word x, Word y, Word z, Word parent)
        : id(id), parent(parent), x(x), y(y), z(z), trackCount(count),
          duration(read<Word>(anim + 4) + 1), remaining(duration),
          stream(anim + 12), subcatalog(stoc) {
        for (Word i = 0; i < trackCount; ++i) {
            auto kind = readCommand(stream);
            auto channel = readCommand(stream);
            auto groupMarker = readCommand(stream);
            tracks[i] = {groupMarker, kind, channel, 0, 0, 0, 0, 0};
        }
    }

    Word id, parent, x, y, z;
    Word originX = 0, originY = 0, scale = 100;
    Word pause = 0;
    Word trackCount, duration, remaining;
    const std::byte* stream;
    const std::byte* subcatalog;
    Word subcatalogSerial = 0;
    Animation* previous = nullptr;
    Animation* next = nullptr;
    std::array<Track, maxTracks> tracks;
};

// 0x10002A00. Each picture track contributes at most one ID to each set per frame.
class PictureIds {
public:
    const Word* begin() const noexcept { return ids_.data(); }
    const Word* end() const noexcept { return ids_.data() + count_; }

    void insert(Word id) {
        auto* end = ids_.data() + count_;
        auto* place = std::lower_bound(ids_.data(), end, id);
        if (place != end && *place == id) return;
        std::move_backward(place, end, end + 1);
        *place = id;
        ++count_;
    }

private:
    std::array<Word, maxTracks> ids_;
    unsigned count_ = 0;
};

bool matchesGroup(Word selector, const Animation& animation) noexcept {
    return (selector & groupMask) == (animation.id & groupMask) &&
           (std::uint16_t(selector) == 0 || std::uint16_t(selector) == std::uint16_t(animation.id));
}

bool matchesStopOrPause(Word selector, const Animation& animation) noexcept {
    return selector == 0 || matchesGroup(selector, animation) ||
           ((selector & groupMask) == (animation.id & groupMask) &&
            std::uint16_t(selector) == std::uint16_t(animation.parent));
}

Word soundId(const Animation& animation, Word id) noexcept {
    return animation.subcatalogSerial == 0 ? id : (animation.subcatalogSerial << 16) | std::uint16_t(id);
}

class AnimationEngine final : public Subscriber {
public:
    explicit AnimationEngine(DispatchOwner& catalog) : catalog_(catalog) {}
    ~AnimationEngine() override;
    const char* __thiscall name() override { return "AnimationEngine"; } // 0x10001290
    bool __thiscall initialize(Dispatch*) override;
    void __thiscall uninitialize() override;
    std::int32_t __thiscall receive(Packet*, Word*) override;

private:
    Word start(Word resource, Word x, Word y, Word z, Word parent);
    Word stop(Word selector);
    void move(Word selector, Word x, Word y, Word z);
    void setScale(Word selector, Word scale, Word originX, Word originY);
    void setPause(Word selector, Word pause);
    Word query(const Word* args) const;
    Word enumerate(Word* ids, Word first, Word limit) const;
    Word findSubcatalog(Word serial) const;
    void tick();
    void tickPicturesAndSound(Animation& animation);
    bool sendTrackEvents(Animation& animation);
    void updateSoundTiming(const Track& track);
    Word showPicture(const Animation&, const Track&, Word picture, Word owner,
                     Word offsetX, Word offsetY, Word scale);
    void releaseResources(const Animation& animation);
    void finish(const Animation& animation, bool stopped);
    void unlink(Animation* animation);

    DispatchOwner& catalog_;
    Dispatch* host_ = nullptr;
    Animation* head_ = nullptr;
    Animation* tail_ = nullptr;
    Word nextSubcatalogSerial_ = 1;
};

AnimationEngine::~AnimationEngine() { // 0x10001120
    while (head_ != nullptr) {
        auto* instance = head_;
        head_ = instance->next;
        delete instance;
    }
}

bool __thiscall AnimationEngine::initialize(Dispatch* host) { // 0x100026A0
    host_ = host;
    for (Word id : events) host_->vtable->subscribe(host_, this, id, 0);
    return true;
}

void __thiscall AnimationEngine::uninitialize() { // 0x10002740, 0x100029B0
    for (auto* animation = head_; animation != nullptr; animation = animation->next) {
        if (animation->id != 0) stop(animation->id);
    }
    for (Word id : events) host_->vtable->unsubscribe(host_, this, id, 0);
}

std::int32_t __thiscall AnimationEngine::receive(Packet* packet, Word* result) { // 0x100027E0
    const auto* args = reinterpret_cast<const Word*>(packet + 1);
    switch (packet->id) {
    case 0x88d8:
        *result = start(std::uint16_t(args[0]), args[1], args[2], args[3], args[0] & groupMask);
        break;
    case 0x88ba:
        *result = stop(args[0]);
        break;
    case 0x88e7:
        move(args[0], args[1], args[2], args[3]);
        break;
    case 0x88e8:
        setScale(args[0], args[1], args[2], args[3]);
        break;
    case 0x88e3:
        setPause(args[0], args[1]);
        *result = 0;
        break;
    case 0x88fe:
        *result = query(args);
        break;
    case 0x8905:
        *result = enumerate(reinterpret_cast<Word*>(args[0]), args[1], args[2]);
        break;
    case 0x8908:
        tick();
        break;
    case 0x8909:
        *result = findSubcatalog(args[0]);
        break;
    default:
        return 0;
    }
    return 1;
}

Word AnimationEngine::start(Word resource, Word x, Word y, Word z, Word parent) { // 0x100013B0
    if (resource == 0) return 1;
    const Word id = resource | (parent & groupMask);
    stop(id);
    const auto* anim = host_->vtable->borrow(host_, resource, animType);
    const auto* stoc = host_->vtable->borrow(host_, resource, stocType);
    if (anim == nullptr) return 0;

    const Word count = read<Word>(anim);
    auto* animation = count <= maxTracks ? new (std::nothrow) Animation(anim, stoc, count, id, x, y, z, parent)
                                        : nullptr;
    if (animation == nullptr) {
        host_->vtable->release(host_, resource, animType);
        if (stoc != nullptr) catalog_.retireSubcatalogRange(stoc);
        return 0;
    }
    if (stoc != nullptr) {
        if (nextSubcatalogSerial_ == 0) ++nextSubcatalogSerial_;
        animation->subcatalogSerial = nextSubcatalogSerial_++;
    }
    animation->previous = tail_;
    if (tail_ == nullptr) head_ = animation;
    else tail_->next = animation;
    tail_ = animation;
    send(host_, 1, id, parent != 0);
    return 1;
}

void AnimationEngine::releaseResources(const Animation& animation) {
    host_->vtable->release(host_, std::uint16_t(animation.id), animType);
    if (animation.subcatalog != nullptr)
        catalog_.retireSubcatalogRange(animation.subcatalog);
}

Word AnimationEngine::stop(Word selector) { // 0x100017D0
    Word found = 0;
    for (auto* animation = head_; animation != nullptr; animation = animation->next) {
        if (!matchesStopOrPause(selector, *animation)) continue;
        animation->remaining = 0;
        for (Word i = 0; i < animation->trackCount; ++i) {
            const Track& track = animation->tracks[i];
            if (track.kind == soundTrack && track.current != 0)
                send(host_, 0x9d0b, soundId(*animation, track.current), 0);
        }
        releaseResources(*animation);
        found = 1;
    }
    return found;
}

void AnimationEngine::move(Word selector, Word x, Word y, Word z) { // 0x100014E0
    for (auto* animation = head_; animation != nullptr; animation = animation->next) {
        if (animation->remaining == 0 || !matchesGroup(selector, *animation)) continue;
        animation->x += x;
        animation->y += y;
        animation->z += z;
        for (Word i = 0; i < animation->trackCount; ++i) {
            const Track& track = animation->tracks[i];
            if (track.kind == animationTrack) {
                move(track.current | Word(animation->id != 0), x, y, z);
            } else if (track.kind == pictureTrack && track.current != 0) {
                send(host_, 0x88ef, track.current, animation->id, x, y, z, 0);
            }
        }
    }
}

void AnimationEngine::setScale(Word selector, Word scale, Word originX, Word originY) { // 0x10001630
    for (auto* animation = head_; animation != nullptr; animation = animation->next) {
        if (animation->remaining == 0 || !matchesGroup(selector, *animation) || animation->scale == scale)
            continue;
        animation->scale = scale;
        animation->originX = originX;
        animation->originY = originY;
        for (Word i = 0; i < animation->trackCount; ++i) {
            const Track& track = animation->tracks[i];
            if (track.kind == animationTrack) {
                setScale(track.current | Word(animation->id != 0), scale, originX, originY);
            } else if (track.kind == pictureTrack && track.current != 0) {
                showPicture(*animation, track, track.current, animation->id, track.offsetX, track.offsetY, scale);
            }
        }
    }
}

void AnimationEngine::setPause(Word selector, Word pause) { // 0x10001A10
    for (auto* animation = head_; animation != nullptr; animation = animation->next) {
        if (!matchesStopOrPause(selector, *animation)) continue;
        animation->pause = pause;
        if (pause == 0) continue;
        for (Word i = 0; i < animation->trackCount; ++i) {
            const Track& track = animation->tracks[i];
            if (track.kind == soundTrack && track.current != 0)
                send(host_, 0x9d0c, track.channel, pause);
        }
    }
}

Word AnimationEngine::query(const Word* args) const { // 0x10001AF0
    for (auto* animation = head_; animation != nullptr; animation = animation->next) {
        if (animation->id != args[0] || animation->remaining == 0) continue;
        if (args[1]) *reinterpret_cast<Word*>(args[1]) = animation->x;
        if (args[2]) *reinterpret_cast<Word*>(args[2]) = animation->y;
        if (args[3]) *reinterpret_cast<Word*>(args[3]) = animation->z;
        if (args[4]) *reinterpret_cast<Word*>(args[4]) = animation->scale;
        if (args[5]) *reinterpret_cast<Word*>(args[5]) = animation->originX;
        if (args[6]) *reinterpret_cast<Word*>(args[6]) = animation->originY;
        if (args[7]) *reinterpret_cast<Word*>(args[7]) = animation->remaining;
        if (args[8]) *reinterpret_cast<Word*>(args[8]) = 0;
        return 1;
    }
    return 0;
}

Word AnimationEngine::enumerate(Word* ids, Word first, Word limit) const { // 0x10001B90
    Word count = 0;
    for (auto* animation = head_; animation != nullptr; animation = animation->next) {
        if (animation->remaining == 0) continue;
        if (count >= first && count - first < limit) ids[count - first] = animation->id;
        ++count;
    }
    return count;
}

Word AnimationEngine::findSubcatalog(Word serial) const { // 0x10002670
    for (auto* animation = head_; animation != nullptr; animation = animation->next) {
        if (std::uint16_t(animation->subcatalogSerial) == std::uint16_t(serial))
            return address(animation->subcatalog);
    }
    return 0;
}

void AnimationEngine::unlink(Animation* animation) {
    if (animation->previous == nullptr) head_ = animation->next;
    else animation->previous->next = animation->next;
    if (animation->next == nullptr) tail_ = animation->previous;
    else animation->next->previous = animation->previous;
}

void AnimationEngine::finish(const Animation& animation, bool stopped) { // 0x100018F0
    for (Word i = 0; i < animation.trackCount; ++i) {
        const Track& track = animation.tracks[i];
        if (track.current == 0) continue;
        if (track.kind == soundTrack) {
            send(host_, 0x9d0b, soundId(animation, track.current), 0);
        } else if (stopped && track.kind == pictureTrack) {
            send(host_, 0x88d1, track.current, animation.id);
        }
    }
    if (!stopped) releaseResources(animation);
}

bool AnimationEngine::sendTrackEvents(Animation& animation) { // 0x10001D13
    bool sent = false;
    for (Word i = 0; i < animation.trackCount; ++i) {
        Track& track = animation.tracks[i];
        if (track.kind != eventTrack) break;
        if (track.wait != 0) {
            --track.wait;
            continue;
        }
        const auto command = readCommand(animation.stream);
        if (command == waitCommand) {
            track.wait = std::uint16_t(readCommand(animation.stream) - 1);
        } else {
            send(host_, command, animation.id, animation.duration - animation.remaining + 1);
            sent = true;
        }
    }
    return sent;
}

void AnimationEngine::tick() { // 0x10001BF0
    send(host_, 9);
    for (auto* animation = head_; animation != nullptr;) {
        auto* next = animation->next;
        if (animation->remaining == 0) {
            unlink(animation);
            finish(*animation, true);
            delete animation;
        } else if (animation->pause == 0) {
            if (animation->remaining == 1) {
                const Word id = animation->id;
                const bool child = animation->parent != 0;
                finish(*animation, false);
                next = animation->next;
                unlink(animation);
                delete animation;
                auto* last = tail_;
                send(host_, 2, id, child);
                if (next == nullptr) next = last == nullptr ? head_ : last->next;
            } else if (sendTrackEvents(*animation)) {
                next = animation->next;
            }
        }
        animation = next;
    }
    for (auto* animation = head_; animation != nullptr;) {
        if (animation->remaining == 0) {
            auto* next = animation->next;
            unlink(animation);
            finish(*animation, true);
            delete animation;
            animation = next;
            continue;
        }
        if (animation->pause == 0) tickPicturesAndSound(*animation);
        animation = animation->next;
    }
}

void AnimationEngine::updateSoundTiming(const Track& track) { // 0x10001EB1
    Word fps = 8;
    struct {
        Packet packet;
        Word arguments[3];
    } query{{24, 0x88df, 2}, {8, address(&fps), 0}};
    if (host_->vtable->send(host_, &query.packet) == 0) return;

    Word position = 0;
    Word state = 0;
    if (send(host_, 0x9d10, track.channel, address(&position), address(&state)) == 0 || state == 0)
        return;
    const auto frame = std::int32_t((position - 0x10000) * fps) / 22050;
    const auto tolerance = std::int32_t(fps) / 3;
    if (frame > std::int32_t(track.elapsed + Word(tolerance))) {
        if (state == 1) send(host_, 0x9d0c, track.channel, 1);
        send(host_, 0x9d0c, track.channel, 1);
    } else if (state == 2 && frame < std::int32_t(track.elapsed - Word(tolerance))) {
        send(host_, 0x9d0c, track.channel, 0);
    }
}

Word AnimationEngine::showPicture(const Animation& animation, const Track& track, Word picture,
                                  Word owner, Word offsetX, Word offsetY, Word scale) {
    const float floatScale = static_cast<float>(scale);
    Word scaleBits;
    std::memcpy(&scaleBits, &floatScale, sizeof(scaleBits));
    return send(host_, 0x88d7, picture, owner, animation.z + track.channel,
                animation.originX - offsetX, animation.originY - offsetY,
                animation.x + offsetX, animation.y + offsetY, scaleBits);
}

void AnimationEngine::tickPicturesAndSound(Animation& animation) { // 0x10001E64
    --animation.remaining;
    Word i = 0;
    while (i < animation.trackCount && animation.tracks[i].kind == eventTrack) ++i;
    PictureIds retired, shown;
    for (; i < animation.trackCount; ++i) {
        Track& track = animation.tracks[i];
        if (track.kind == soundTrack && track.current != 0) updateSoundTiming(track);
        if (track.wait != 0) {
            --track.wait;
            ++track.elapsed;
            continue;
        }
        track.elapsed = 0;
        const auto command = readCommand(animation.stream);
        if (command == waitCommand) {
            track.wait = std::uint16_t(readCommand(animation.stream) - 1);
            continue;
        }
        switch (track.kind) {
        case soundTrack:
            send(host_, 0x9d0a, soundId(animation, command), track.channel);
            break;
        case animationTrack:
            start(command, animation.x, animation.y, animation.z, animation.id);
            break;
        case pictureTrack:
            if (command == 0) {
                retired.insert(track.current);
            } else {
                track.offsetX = readCommand(animation.stream);
                track.offsetY = readCommand(animation.stream);
                if (track.current != 0 && track.current != command) retired.insert(track.current);
                shown.insert(command);
                const Word owner = track.groupMarker == animation.remaining ? animation.id & groupMask : animation.id;
                if (showPicture(animation, track, command, owner, Word(std::int16_t(track.offsetX)),
                                Word(std::int16_t(track.offsetY)), animation.scale) == 0) {
                    for (Word j = 0; j < animation.trackCount; ++j) {
                        Track& other = animation.tracks[j];
                        if (other.kind == pictureTrack && other.current == command) other.current = 1;
                    }
                }
            }
            break;
        }
        track.current = command;
    }

    auto* visible = shown.begin();
    for (Word id : retired) {
        while (visible != shown.end() && *visible < id) ++visible;
        if (visible == shown.end() || *visible != id) send(host_, 0x88d1, id, animation.id);
    }
}

} // namespace

Subscriber* createAnimationSubscriber(DispatchOwner& catalog) {
    return new (std::nothrow) AnimationEngine(catalog); // 0x1000A775
}

} // namespace nr2003::paintkit::play50
