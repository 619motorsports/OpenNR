#ifndef _WIN32

#include "win32_compat.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace {

constexpr int kMixerSampleRate = 44100;
constexpr int kMixerChannels   = 2;

float ds_volume_to_gain(LONG volume_hundredths_db) {
    if (volume_hundredths_db <= DSBVOLUME_MIN) {
        return 0.0f;
    }
    if (volume_hundredths_db >= DSBVOLUME_MAX) {
        return 1.0f;
    }
    return std::pow(10.0f, static_cast<float>(volume_hundredths_db) / 2000.0f);
}

void ds_pan_to_gains(LONG pan_hundredths_db, float& left_gain, float& right_gain) {
    if (pan_hundredths_db == DSBPAN_CENTER) {
        left_gain = 1.0f;
        right_gain = 1.0f;
        return;
    }
    if (pan_hundredths_db < 0) {
        left_gain = 1.0f;
        right_gain = ds_volume_to_gain(pan_hundredths_db);
    } else {
        left_gain = ds_volume_to_gain(-pan_hundredths_db);
        right_gain = 1.0f;
    }
}

struct ListenerState {
    D3DVECTOR position{0.0f, 0.0f, 0.0f};
    D3DVECTOR velocity{0.0f, 0.0f, 0.0f};
    D3DVECTOR orient_front{0.0f, 0.0f, 1.0f};
    D3DVECTOR orient_top{0.0f, 1.0f, 0.0f};
    D3DVALUE  distance_factor = DS3D_DEFAULTDISTANCEFACTOR;
    D3DVALUE  rolloff_factor  = DS3D_DEFAULTROLLOFFFACTOR;
    D3DVALUE  doppler_factor  = DS3D_DEFAULTDOPPLERFACTOR;
};

struct Buffer3DState {
    D3DVECTOR position{0.0f, 0.0f, 0.0f};
    D3DVECTOR velocity{0.0f, 0.0f, 0.0f};
    D3DVECTOR cone_orientation{0.0f, 0.0f, 1.0f};
    DWORD     inside_cone_angle = 360;
    DWORD     outside_cone_angle = 360;
    LONG      cone_outside_volume = 0;
    D3DVALUE  min_distance = 1.0f;
    D3DVALUE  max_distance = 1000000000.0f;
    DWORD     mode = DS3DMODE_NORMAL;
};

class SdlDirectSound;
class SdlDirectSoundBuffer;

// -----------------------------------------------------------------------------
// IDirectSound3DListener implementation (delegates to SdlDirectSound)
// -----------------------------------------------------------------------------

class SdlDirectSound3DListener final : public IDirectSound3DListener {
public:
    explicit SdlDirectSound3DListener(SdlDirectSound* owner, IUnknown* parent_unk)
        : owner_(owner), parent_unk_(parent_unk) {}

    STDMETHOD(QueryInterface)(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == IID_IUnknown || riid == IID_IDirectSound3DListener) {
            *ppv = static_cast<IDirectSound3DListener*>(this);
            AddRef();
            return S_OK;
        }
        if (parent_unk_) {
            return parent_unk_->QueryInterface(riid, ppv);
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    STDMETHOD_(ULONG, AddRef)() override {
        return parent_unk_ ? parent_unk_->AddRef() : 1u;
    }

    STDMETHOD_(ULONG, Release)() override {
        return parent_unk_ ? parent_unk_->Release() : 1u;
    }

    STDMETHOD(GetAllParameters)(LPDS3DLISTENER p) override;
    STDMETHOD(GetDistanceFactor)(D3DVALUE* v) override;
    STDMETHOD(GetDopplerFactor)(D3DVALUE* v) override;
    STDMETHOD(GetOrientation)(D3DVECTOR* front, D3DVECTOR* top) override;
    STDMETHOD(GetPosition)(D3DVECTOR* v) override;
    STDMETHOD(GetRolloffFactor)(D3DVALUE* v) override;
    STDMETHOD(GetVelocity)(D3DVECTOR* v) override;
    STDMETHOD(SetAllParameters)(LPCDS3DLISTENER p, DWORD apply) override;
    STDMETHOD(SetDistanceFactor)(D3DVALUE v, DWORD apply) override;
    STDMETHOD(SetDopplerFactor)(D3DVALUE v, DWORD apply) override;
    STDMETHOD(SetOrientation)(D3DVALUE xf, D3DVALUE yf, D3DVALUE zf,
                              D3DVALUE xt, D3DVALUE yt, D3DVALUE zt, DWORD apply) override;
    STDMETHOD(SetPosition)(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD apply) override;
    STDMETHOD(SetRolloffFactor)(D3DVALUE v, DWORD apply) override;
    STDMETHOD(SetVelocity)(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD apply) override;
    STDMETHOD(CommitDeferredSettings)() override;

private:
    SdlDirectSound* owner_;
    IUnknown*       parent_unk_;
};

// -----------------------------------------------------------------------------
// IDirectSound3DBuffer implementation (delegates to SdlDirectSoundBuffer)
// -----------------------------------------------------------------------------

class SdlDirectSound3DBuffer final : public IDirectSound3DBuffer {
public:
    explicit SdlDirectSound3DBuffer(SdlDirectSoundBuffer* parent) : parent_(parent) {}

    STDMETHOD(QueryInterface)(REFIID riid, void** ppv) override;
    STDMETHOD_(ULONG, AddRef)() override;
    STDMETHOD_(ULONG, Release)() override;

    STDMETHOD(GetAllParameters)(LPDS3DBUFFER p) override;
    STDMETHOD(GetConeAngles)(LPDWORD inside, LPDWORD outside) override;
    STDMETHOD(GetConeOrientation)(D3DVECTOR* v) override;
    STDMETHOD(GetConeOutsideVolume)(LPLONG v) override;
    STDMETHOD(GetMaxDistance)(D3DVALUE* v) override;
    STDMETHOD(GetMinDistance)(D3DVALUE* v) override;
    STDMETHOD(GetMode)(LPDWORD v) override;
    STDMETHOD(GetPosition)(D3DVECTOR* v) override;
    STDMETHOD(GetVelocity)(D3DVECTOR* v) override;
    STDMETHOD(SetAllParameters)(LPCDS3DBUFFER p, DWORD apply) override;
    STDMETHOD(SetConeAngles)(DWORD inside, DWORD outside, DWORD apply) override;
    STDMETHOD(SetConeOrientation)(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD apply) override;
    STDMETHOD(SetConeOutsideVolume)(LONG v, DWORD apply) override;
    STDMETHOD(SetMaxDistance)(D3DVALUE v, DWORD apply) override;
    STDMETHOD(SetMinDistance)(D3DVALUE v, DWORD apply) override;
    STDMETHOD(SetMode)(DWORD v, DWORD apply) override;
    STDMETHOD(SetPosition)(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD apply) override;
    STDMETHOD(SetVelocity)(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD apply) override;

private:
    SdlDirectSoundBuffer* parent_;
};

// -----------------------------------------------------------------------------
// IDirectSoundBuffer implementation
// -----------------------------------------------------------------------------

class SdlDirectSoundBuffer final : public IDirectSoundBuffer {
public:
    SdlDirectSoundBuffer(SdlDirectSound* owner,
                         DWORD flags,
                         const WAVEFORMATEX& fmt,
                         std::shared_ptr<std::vector<std::uint8_t>> pcm_data)
        : owner_(owner),
          flags_(flags),
          format_(fmt),
          pcm_(std::move(pcm_data)),
          frequency_(fmt.nSamplesPerSec > 0 ? fmt.nSamplesPerSec : static_cast<DWORD>(kMixerSampleRate)),
          listener_iface_(owner, this),
          ds3d_iface_(this) {}

    ~SdlDirectSoundBuffer() override;

    STDMETHOD(QueryInterface)(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == IID_IUnknown || riid == IID_IDirectSoundBuffer) {
            *ppv = static_cast<IDirectSoundBuffer*>(this);
            AddRef();
            return S_OK;
        }
        if (riid == IID_IDirectSound3DListener && (flags_ & DSBCAPS_PRIMARYBUFFER) != 0) {
            *ppv = static_cast<IDirectSound3DListener*>(&listener_iface_);
            AddRef();
            return S_OK;
        }
        if (riid == IID_IDirectSound3DBuffer && (flags_ & DSBCAPS_CTRL3D) != 0) {
            *ppv = static_cast<IDirectSound3DBuffer*>(&ds3d_iface_);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    STDMETHOD_(ULONG, AddRef)() override {
        return ++ref_count_;
    }

    STDMETHOD_(ULONG, Release)() override {
        const ULONG n = --ref_count_;
        if (n == 0) {
            delete this;
        }
        return n;
    }

    STDMETHOD(GetCaps)(LPDSBCAPS caps) override {
        if (!caps) return DSERR_INVALIDPARAM;
        std::memset(caps, 0, sizeof(*caps));
        caps->dwSize = sizeof(*caps);
        caps->dwFlags = flags_;
        caps->dwBufferBytes = pcm_ ? static_cast<DWORD>(pcm_->size()) : 0u;
        return DS_OK;
    }

    STDMETHOD(GetCurrentPosition)(LPDWORD play_cursor, LPDWORD write_cursor) override {
        std::lock_guard<std::mutex> lock(state_mutex_);
        const DWORD byte_align = std::max<DWORD>(1u, format_.nBlockAlign);
        const DWORD size_bytes = pcm_ ? static_cast<DWORD>(pcm_->size()) : 0u;
        DWORD play_bytes = 0;
        if (size_bytes > 0) {
            play_bytes = (static_cast<DWORD>(play_frame_) * byte_align) % size_bytes;
        }
        if (play_cursor) *play_cursor = play_bytes;
        if (write_cursor) {
            const DWORD ahead = std::min<DWORD>(size_bytes, byte_align * 256u);
            *write_cursor = size_bytes > 0 ? ((play_bytes + ahead) % size_bytes) : 0u;
        }
        return DS_OK;
    }

    STDMETHOD(GetFormat)(LPWAVEFORMATEX wfx, DWORD allocated, LPDWORD written) override {
        if (written) *written = sizeof(WAVEFORMATEX);
        if (!wfx) return DS_OK;
        if (allocated < sizeof(WAVEFORMATEX)) return DSERR_INVALIDPARAM;
        std::memcpy(wfx, &format_, sizeof(WAVEFORMATEX));
        return DS_OK;
    }

    STDMETHOD(GetVolume)(LPLONG vol) override {
        if (!vol) return DSERR_INVALIDPARAM;
        std::lock_guard<std::mutex> lock(state_mutex_);
        *vol = volume_;
        return DS_OK;
    }

    STDMETHOD(GetPan)(LPLONG pan) override {
        if (!pan) return DSERR_INVALIDPARAM;
        std::lock_guard<std::mutex> lock(state_mutex_);
        *pan = pan_;
        return DS_OK;
    }

    STDMETHOD(GetFrequency)(LPDWORD freq) override {
        if (!freq) return DSERR_INVALIDPARAM;
        std::lock_guard<std::mutex> lock(state_mutex_);
        *freq = frequency_;
        return DS_OK;
    }

    STDMETHOD(GetStatus)(LPDWORD status) override {
        if (!status) return DSERR_INVALIDPARAM;
        std::lock_guard<std::mutex> lock(state_mutex_);
        DWORD st = 0;
        if (playing_) {
            st |= DSBSTATUS_PLAYING;
            if (looping_) st |= DSBSTATUS_LOOPING;
        }
        *status = st;
        return DS_OK;
    }

    STDMETHOD(Initialize)(IDirectSound* /*ds*/, LPCDSBUFFERDESC /*desc*/) override {
        return DS_OK;
    }

    STDMETHOD(Lock)(DWORD offset, DWORD bytes,
                    LPVOID* ptr1, LPDWORD bytes1,
                    LPVOID* ptr2, LPDWORD bytes2,
                    DWORD flags) override {
        if (!ptr1 || !bytes1 || !pcm_ || pcm_->empty()) {
            return DSERR_INVALIDPARAM;
        }
        std::lock_guard<std::mutex> lock(state_mutex_);
        const DWORD total = static_cast<DWORD>(pcm_->size());
        if ((flags & DSBLOCK_ENTIREBUFFER) != 0) {
            offset = 0;
            bytes = total;
        } else if ((flags & DSBLOCK_FROMWRITECURSOR) != 0) {
            const DWORD align = std::max<DWORD>(1u, format_.nBlockAlign);
            offset = (static_cast<DWORD>(play_frame_) * align) % total;
        }
        if (offset >= total) {
            offset %= total;
        }
        if (bytes > total) {
            bytes = total;
        }
        const DWORD first = std::min(bytes, total - offset);
        const DWORD second = bytes - first;

        *ptr1 = pcm_->data() + offset;
        *bytes1 = first;
        if (ptr2 && bytes2) {
            if (second > 0) {
                *ptr2 = pcm_->data();
                *bytes2 = second;
            } else {
                *ptr2 = nullptr;
                *bytes2 = 0;
            }
        }
        return DS_OK;
    }

    STDMETHOD(Play)(DWORD /*reserved*/, DWORD /*priority*/, DWORD flags) override {
        std::lock_guard<std::mutex> lock(state_mutex_);
        playing_ = true;
        looping_ = (flags & DSBPLAY_LOOPING) != 0;
        return DS_OK;
    }

    STDMETHOD(SetCurrentPosition)(DWORD new_pos) override {
        std::lock_guard<std::mutex> lock(state_mutex_);
        const DWORD align = std::max<DWORD>(1u, format_.nBlockAlign);
        const DWORD total = pcm_ ? static_cast<DWORD>(pcm_->size()) : 0u;
        if (total > 0) {
            new_pos %= total;
        }
        play_frame_ = static_cast<double>(new_pos / align);
        return DS_OK;
    }

    STDMETHOD(SetFormat)(LPCWAVEFORMATEX wfx) override {
        if (!wfx) return DSERR_INVALIDPARAM;
        std::lock_guard<std::mutex> lock(state_mutex_);
        format_ = *wfx;
        if (format_.nSamplesPerSec > 0) {
            frequency_ = format_.nSamplesPerSec;
        }
        return DS_OK;
    }

    STDMETHOD(SetVolume)(LONG vol) override {
        std::lock_guard<std::mutex> lock(state_mutex_);
        volume_ = std::clamp<LONG>(vol, DSBVOLUME_MIN, DSBVOLUME_MAX);
        return DS_OK;
    }

    STDMETHOD(SetPan)(LONG pan) override {
        std::lock_guard<std::mutex> lock(state_mutex_);
        pan_ = std::clamp<LONG>(pan, DSBPAN_LEFT, DSBPAN_RIGHT);
        return DS_OK;
    }

    STDMETHOD(SetFrequency)(DWORD freq) override {
        std::lock_guard<std::mutex> lock(state_mutex_);
        if (freq == DSBFREQUENCY_ORIGINAL) {
            frequency_ = format_.nSamplesPerSec > 0 ? format_.nSamplesPerSec : static_cast<DWORD>(kMixerSampleRate);
        } else {
            frequency_ = std::clamp<DWORD>(freq, 100u, 200000u);
        }
        return DS_OK;
    }

    STDMETHOD(Stop)() override {
        std::lock_guard<std::mutex> lock(state_mutex_);
        playing_ = false;
        return DS_OK;
    }

    STDMETHOD(Unlock)(LPVOID /*p1*/, DWORD /*b1*/, LPVOID /*p2*/, DWORD /*b2*/) override {
        return DS_OK;
    }

    STDMETHOD(Restore)() override {
        return DS_OK;
    }

    // Software-mixes this buffer into interleaved float stereo output.
    void mix_into(float* out_stereo, int frames, const ListenerState& listener) {
        if ((flags_ & DSBCAPS_PRIMARYBUFFER) != 0) {
            return;
        }
        std::lock_guard<std::mutex> lock(state_mutex_);
        if (!playing_ || !pcm_ || pcm_->empty()) {
            return;
        }

        const int channels = std::max<int>(1, static_cast<int>(format_.nChannels));
        const int bits = format_.wBitsPerSample > 0 ? static_cast<int>(format_.wBitsPerSample) : 16;
        const int bytes_per_sample = std::max(1, bits / 8);
        const int frame_stride = channels * bytes_per_sample;
        const std::size_t total_frames = pcm_->size() / static_cast<std::size_t>(frame_stride);
        if (total_frames == 0) {
            playing_ = false;
            return;
        }

        float gain = ds_volume_to_gain(volume_);
        float pan_l = 1.0f;
        float pan_r = 1.0f;
        ds_pan_to_gains(pan_, pan_l, pan_r);

        // 3D distance attenuation & stereo spatialization
        if ((flags_ & DSBCAPS_CTRL3D) != 0 && ds3d_.mode != DS3DMODE_DISABLE) {
            float dx = ds3d_.position.x;
            float dy = ds3d_.position.y;
            float dz = ds3d_.position.z;
            if (ds3d_.mode == DS3DMODE_NORMAL) {
                dx -= listener.position.x;
                dy -= listener.position.y;
                dz -= listener.position.z;
            }
            const float dist = std::sqrt(dx * dx + dy * dy + dz * dz) * listener.distance_factor;
            const float min_d = std::max(0.001f, ds3d_.min_distance);
            const float max_d = std::max(min_d, ds3d_.max_distance);
            if ((flags_ & DSBCAPS_MUTE3DATMAXDISTANCE) != 0 && dist >= max_d) {
                gain = 0.0f;
            } else {
                const float clamped_d = std::clamp(dist, min_d, max_d);
                const float rolloff = std::max(0.0f, listener.rolloff_factor);
                const float atten = min_d / (min_d + rolloff * (clamped_d - min_d));
                gain *= atten;
            }

            if (dist > 1e-4f) {
                // Compute listener right vector = top x front (left-handed DirectSound coords)
                const float rx = listener.orient_top.y * listener.orient_front.z -
                                 listener.orient_top.z * listener.orient_front.y;
                const float ry = listener.orient_top.z * listener.orient_front.x -
                                 listener.orient_top.x * listener.orient_front.z;
                const float rz = listener.orient_top.x * listener.orient_front.y -
                                 listener.orient_top.y * listener.orient_front.x;
                const float rlen = std::sqrt(rx * rx + ry * ry + rz * rz);
                if (rlen > 1e-4f) {
                    const float inv_d = 1.0f / std::sqrt(dx * dx + dy * dy + dz * dz);
                    const float pan3d = std::clamp(((dx * rx + dy * ry + dz * rz) / rlen) * inv_d, -1.0f, 1.0f);
                    pan_l *= std::sqrt(0.5f * (1.0f - pan3d));
                    pan_r *= std::sqrt(0.5f * (1.0f + pan3d));
                }
            }
        }

        const float gain_l = gain * pan_l;
        const float gain_r = gain * pan_r;
        const double step = static_cast<double>(frequency_) / static_cast<double>(kMixerSampleRate);

        auto read_sample = [&](std::size_t frame_idx, int ch) -> float {
            const std::uint8_t* ptr = pcm_->data() + frame_idx * static_cast<std::size_t>(frame_stride) +
                                      static_cast<std::size_t>(ch * bytes_per_sample);
            if (bits == 8) {
                return (static_cast<float>(ptr[0]) - 128.0f) / 128.0f;
            }
            std::int16_t s16 = 0;
            std::memcpy(&s16, ptr, sizeof(s16));
            return static_cast<float>(s16) / 32768.0f;
        };

        for (int i = 0; i < frames; ++i) {
            if (play_frame_ >= static_cast<double>(total_frames)) {
                if (looping_) {
                    play_frame_ = std::fmod(play_frame_, static_cast<double>(total_frames));
                } else {
                    playing_ = false;
                    play_frame_ = 0.0;
                    break;
                }
            }

            const std::size_t idx0 = static_cast<std::size_t>(play_frame_);
            const std::size_t idx1 = (idx0 + 1u < total_frames) ? (idx0 + 1u) : (looping_ ? 0u : idx0);
            const float frac = static_cast<float>(play_frame_ - static_cast<double>(idx0));

            const float s0_l = read_sample(idx0, 0);
            const float s1_l = read_sample(idx1, 0);
            const float sample_l = s0_l + (s1_l - s0_l) * frac;

            float sample_r = sample_l;
            if (channels >= 2) {
                const float s0_r = read_sample(idx0, 1);
                const float s1_r = read_sample(idx1, 1);
                sample_r = s0_r + (s1_r - s0_r) * frac;
            }

            out_stereo[i * 2 + 0] += sample_l * gain_l;
            out_stereo[i * 2 + 1] += sample_r * gain_r;
            play_frame_ += step;
        }
    }

    SdlDirectSoundBuffer* duplicate() const {
        return new SdlDirectSoundBuffer(owner_, flags_, format_, pcm_);
    }

    std::mutex& state_mutex() { return state_mutex_; }
    Buffer3DState& ds3d() { return ds3d_; }

private:
    std::atomic<ULONG>                          ref_count_{1};
    SdlDirectSound*                             owner_;
    DWORD                                       flags_;
    WAVEFORMATEX                                format_;
    std::shared_ptr<std::vector<std::uint8_t>>  pcm_;
    std::mutex                                  state_mutex_;
    bool                                        playing_ = false;
    bool                                        looping_ = false;
    double                                      play_frame_ = 0.0;
    LONG                                        volume_ = DSBVOLUME_MAX;
    LONG                                        pan_ = DSBPAN_CENTER;
    DWORD                                       frequency_;
    Buffer3DState                               ds3d_{};
    SdlDirectSound3DListener                    listener_iface_;
    SdlDirectSound3DBuffer                      ds3d_iface_;
};

// -----------------------------------------------------------------------------
// IDirectSound implementation (owns SDL3 audio device stream & mixer)
// -----------------------------------------------------------------------------

class SdlDirectSound final : public IDirectSound {
public:
    SdlDirectSound() = default;

    ~SdlDirectSound() override {
        if (stream_) {
            SDL_DestroyAudioStream(stream_);
            stream_ = nullptr;
        }
    }

    bool init_audio() {
        if (stream_) {
            return true;
        }
        if ((SDL_WasInit(SDL_INIT_AUDIO) & SDL_INIT_AUDIO) == 0) {
            if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
                return false;
            }
        }
        SDL_AudioSpec spec{};
        spec.format = SDL_AUDIO_F32;
        spec.channels = kMixerChannels;
        spec.freq = kMixerSampleRate;

        stream_ = SDL_OpenAudioDeviceStream(
            SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, &SdlDirectSound::audio_callback, this);
        if (stream_) {
            SDL_ResumeAudioStreamDevice(stream_);
        }
        return true;
    }

    void register_buffer(SdlDirectSoundBuffer* buf) {
        std::lock_guard<std::mutex> lock(mixer_mutex_);
        buffers_.push_back(buf);
    }

    void unregister_buffer(SdlDirectSoundBuffer* buf) {
        std::lock_guard<std::mutex> lock(mixer_mutex_);
        buffers_.erase(std::remove(buffers_.begin(), buffers_.end(), buf), buffers_.end());
    }

    std::mutex& listener_mutex() { return listener_mutex_; }
    ListenerState& listener_state() { return listener_; }

    STDMETHOD(QueryInterface)(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == IID_IUnknown || riid == IID_IDirectSound) {
            *ppv = static_cast<IDirectSound*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    STDMETHOD_(ULONG, AddRef)() override { return ++ref_count_; }

    STDMETHOD_(ULONG, Release)() override {
        const ULONG n = --ref_count_;
        if (n == 0) {
            delete this;
        }
        return n;
    }

    STDMETHOD(CreateSoundBuffer)(LPCDSBUFFERDESC desc, IDirectSoundBuffer** out, IUnknown* /*outer*/) override {
        if (!desc || !out) return DSERR_INVALIDPARAM;

        WAVEFORMATEX fmt{};
        if (desc->lpwfxFormat) {
            fmt = *desc->lpwfxFormat;
        } else {
            fmt.wFormatTag = WAVE_FORMAT_PCM;
            fmt.nChannels = 2;
            fmt.nSamplesPerSec = static_cast<DWORD>(kMixerSampleRate);
            fmt.wBitsPerSample = 16;
            fmt.nBlockAlign = 4;
            fmt.nAvgBytesPerSec = fmt.nSamplesPerSec * fmt.nBlockAlign;
        }

        auto pcm = std::make_shared<std::vector<std::uint8_t>>(desc->dwBufferBytes, 0u);
        auto* buf = new SdlDirectSoundBuffer(this, desc->dwFlags, fmt, std::move(pcm));
        register_buffer(buf);
        *out = buf;
        return DS_OK;
    }

    STDMETHOD(GetCaps)(LPDSCAPS caps) override {
        if (!caps) return DSERR_INVALIDPARAM;
        std::memset(caps, 0, sizeof(*caps));
        caps->dwSize = sizeof(*caps);
        caps->dwMinSecondarySampleRate = 100;
        caps->dwMaxSecondarySampleRate = 200000;
        caps->dwPrimaryBuffers = 1;
        caps->dwMaxHwMixingAllBuffers = 64;
        caps->dwMaxHwMixingStaticBuffers = 64;
        caps->dwMaxHwMixingStreamingBuffers = 64;
        caps->dwFreeHwMixingAllBuffers = 64;
        caps->dwFreeHwMixingStaticBuffers = 64;
        caps->dwFreeHwMixingStreamingBuffers = 64;
        caps->dwMaxHw3DAllBuffers = 64;
        caps->dwFreeHw3DAllBuffers = 64;
        return DS_OK;
    }

    STDMETHOD(DuplicateSoundBuffer)(IDirectSoundBuffer* original, IDirectSoundBuffer** out) override {
        if (!original || !out) return DSERR_INVALIDPARAM;
        auto* src = static_cast<SdlDirectSoundBuffer*>(original);
        auto* dup = src->duplicate();
        register_buffer(dup);
        *out = dup;
        return DS_OK;
    }

    STDMETHOD(SetCooperativeLevel)(HWND /*hwnd*/, DWORD /*level*/) override { return DS_OK; }
    STDMETHOD(Compact)() override { return DS_OK; }
    STDMETHOD(GetSpeakerConfig)(LPDWORD cfg) override {
        if (cfg) *cfg = 2u; // Stereo
        return DS_OK;
    }
    STDMETHOD(SetSpeakerConfig)(DWORD /*cfg*/) override { return DS_OK; }
    STDMETHOD(Initialize)(LPCGUID /*device*/) override {
        init_audio();
        return DS_OK;
    }

private:
    static void SDLCALL audio_callback(void* userdata, SDL_AudioStream* stream,
                                       int additional_amount, int /*total_amount*/) {
        if (!userdata || !stream || additional_amount <= 0) {
            return;
        }
        auto* self = static_cast<SdlDirectSound*>(userdata);
        const int frames = additional_amount / static_cast<int>(sizeof(float) * kMixerChannels);
        if (frames <= 0) {
            return;
        }

        std::vector<float> mix_buf(static_cast<std::size_t>(frames * kMixerChannels), 0.0f);

        ListenerState listener_copy{};
        {
            std::lock_guard<std::mutex> lock(self->listener_mutex_);
            listener_copy = self->listener_;
        }

        {
            std::lock_guard<std::mutex> lock(self->mixer_mutex_);
            for (SdlDirectSoundBuffer* buf : self->buffers_) {
                if (buf) {
                    buf->mix_into(mix_buf.data(), frames, listener_copy);
                }
            }
        }

        for (float& s : mix_buf) {
            s = std::clamp(s, -1.0f, 1.0f);
        }
        SDL_PutAudioStreamData(stream, mix_buf.data(),
                               static_cast<int>(mix_buf.size() * sizeof(float)));
    }

    std::atomic<ULONG>                  ref_count_{1};
    SDL_AudioStream*                    stream_ = nullptr;
    std::mutex                          mixer_mutex_;
    std::vector<SdlDirectSoundBuffer*>  buffers_;
    std::mutex                          listener_mutex_;
    ListenerState                       listener_{};
};

SdlDirectSoundBuffer::~SdlDirectSoundBuffer() {
    if (owner_) {
        owner_->unregister_buffer(this);
    }
}

// -----------------------------------------------------------------------------
// SdlDirectSound3DListener method definitions
// -----------------------------------------------------------------------------

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::GetAllParameters(LPDS3DLISTENER p) {
    if (!p) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    const auto& l = owner_->listener_state();
    p->dwSize = sizeof(*p);
    p->vPosition = l.position;
    p->vVelocity = l.velocity;
    p->vOrientFront = l.orient_front;
    p->vOrientTop = l.orient_top;
    p->flDistanceFactor = l.distance_factor;
    p->flRolloffFactor = l.rolloff_factor;
    p->flDopplerFactor = l.doppler_factor;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::GetDistanceFactor(D3DVALUE* v) {
    if (!v) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    *v = owner_->listener_state().distance_factor;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::GetDopplerFactor(D3DVALUE* v) {
    if (!v) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    *v = owner_->listener_state().doppler_factor;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::GetOrientation(D3DVECTOR* front, D3DVECTOR* top) {
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    if (front) *front = owner_->listener_state().orient_front;
    if (top) *top = owner_->listener_state().orient_top;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::GetPosition(D3DVECTOR* v) {
    if (!v) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    *v = owner_->listener_state().position;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::GetRolloffFactor(D3DVALUE* v) {
    if (!v) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    *v = owner_->listener_state().rolloff_factor;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::GetVelocity(D3DVECTOR* v) {
    if (!v) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    *v = owner_->listener_state().velocity;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::SetAllParameters(LPCDS3DLISTENER p, DWORD /*apply*/) {
    if (!p) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    auto& l = owner_->listener_state();
    l.position = p->vPosition;
    l.velocity = p->vVelocity;
    l.orient_front = p->vOrientFront;
    l.orient_top = p->vOrientTop;
    l.distance_factor = p->flDistanceFactor;
    l.rolloff_factor = p->flRolloffFactor;
    l.doppler_factor = p->flDopplerFactor;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::SetDistanceFactor(D3DVALUE v, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    owner_->listener_state().distance_factor = v;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::SetDopplerFactor(D3DVALUE v, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    owner_->listener_state().doppler_factor = v;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::SetOrientation(D3DVALUE xf, D3DVALUE yf, D3DVALUE zf,
                                                                   D3DVALUE xt, D3DVALUE yt, D3DVALUE zt,
                                                                   DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    owner_->listener_state().orient_front = {xf, yf, zf};
    owner_->listener_state().orient_top = {xt, yt, zt};
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::SetPosition(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    owner_->listener_state().position = {x, y, z};
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::SetRolloffFactor(D3DVALUE v, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    owner_->listener_state().rolloff_factor = v;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::SetVelocity(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(owner_->listener_mutex());
    owner_->listener_state().velocity = {x, y, z};
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DListener::CommitDeferredSettings() {
    return DS_OK;
}

// -----------------------------------------------------------------------------
// SdlDirectSound3DBuffer method definitions
// -----------------------------------------------------------------------------

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::QueryInterface(REFIID riid, void** ppv) {
    return parent_->QueryInterface(riid, ppv);
}

ULONG STDMETHODCALLTYPE SdlDirectSound3DBuffer::AddRef() { return parent_->AddRef(); }
ULONG STDMETHODCALLTYPE SdlDirectSound3DBuffer::Release() { return parent_->Release(); }

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::GetAllParameters(LPDS3DBUFFER p) {
    if (!p) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    const auto& d = parent_->ds3d();
    p->dwSize = sizeof(*p);
    p->vPosition = d.position;
    p->vVelocity = d.velocity;
    p->dwInsideConeAngle = d.inside_cone_angle;
    p->dwOutsideConeAngle = d.outside_cone_angle;
    p->vConeOrientation = d.cone_orientation;
    p->lConeOutsideVolume = d.cone_outside_volume;
    p->flMinDistance = d.min_distance;
    p->flMaxDistance = d.max_distance;
    p->dwMode = d.mode;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::GetConeAngles(LPDWORD inside, LPDWORD outside) {
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    if (inside) *inside = parent_->ds3d().inside_cone_angle;
    if (outside) *outside = parent_->ds3d().outside_cone_angle;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::GetConeOrientation(D3DVECTOR* v) {
    if (!v) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    *v = parent_->ds3d().cone_orientation;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::GetConeOutsideVolume(LPLONG v) {
    if (!v) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    *v = parent_->ds3d().cone_outside_volume;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::GetMaxDistance(D3DVALUE* v) {
    if (!v) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    *v = parent_->ds3d().max_distance;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::GetMinDistance(D3DVALUE* v) {
    if (!v) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    *v = parent_->ds3d().min_distance;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::GetMode(LPDWORD v) {
    if (!v) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    *v = parent_->ds3d().mode;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::GetPosition(D3DVECTOR* v) {
    if (!v) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    *v = parent_->ds3d().position;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::GetVelocity(D3DVECTOR* v) {
    if (!v) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    *v = parent_->ds3d().velocity;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::SetAllParameters(LPCDS3DBUFFER p, DWORD /*apply*/) {
    if (!p) return DSERR_INVALIDPARAM;
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    auto& d = parent_->ds3d();
    d.position = p->vPosition;
    d.velocity = p->vVelocity;
    d.inside_cone_angle = p->dwInsideConeAngle;
    d.outside_cone_angle = p->dwOutsideConeAngle;
    d.cone_orientation = p->vConeOrientation;
    d.cone_outside_volume = p->lConeOutsideVolume;
    d.min_distance = p->flMinDistance;
    d.max_distance = p->flMaxDistance;
    d.mode = p->dwMode;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::SetConeAngles(DWORD inside, DWORD outside, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    parent_->ds3d().inside_cone_angle = inside;
    parent_->ds3d().outside_cone_angle = outside;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::SetConeOrientation(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    parent_->ds3d().cone_orientation = {x, y, z};
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::SetConeOutsideVolume(LONG v, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    parent_->ds3d().cone_outside_volume = v;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::SetMaxDistance(D3DVALUE v, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    parent_->ds3d().max_distance = v;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::SetMinDistance(D3DVALUE v, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    parent_->ds3d().min_distance = v;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::SetMode(DWORD v, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    parent_->ds3d().mode = v;
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::SetPosition(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    parent_->ds3d().position = {x, y, z};
    return DS_OK;
}

HRESULT STDMETHODCALLTYPE SdlDirectSound3DBuffer::SetVelocity(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD /*apply*/) {
    std::lock_guard<std::mutex> lock(parent_->state_mutex());
    parent_->ds3d().velocity = {x, y, z};
    return DS_OK;
}

// -----------------------------------------------------------------------------
// Portable RIFF WAV / MMIO Stream
// -----------------------------------------------------------------------------

struct MmioStream {
    std::vector<std::uint8_t> owned_data;
    const std::uint8_t*       data = nullptr;
    std::size_t               size = 0;
    std::size_t               pos = 0;
};

bool mmio_read_u32_le(MmioStream* s, DWORD& out) {
    if (!s || s->pos + 4u > s->size) {
        return false;
    }
    const std::uint8_t* p = s->data + s->pos;
    out = static_cast<DWORD>(p[0]) |
          (static_cast<DWORD>(p[1]) << 8) |
          (static_cast<DWORD>(p[2]) << 16) |
          (static_cast<DWORD>(p[3]) << 24);
    s->pos += 4u;
    return true;
}

} // namespace

// -----------------------------------------------------------------------------
// Public DirectSound & MMIO Entry Points
// -----------------------------------------------------------------------------

HRESULT WINAPI DirectSoundCreate(LPCGUID /*pcGuidDevice*/, LPDIRECTSOUND* ppDS, IUnknown* /*pUnkOuter*/) {
    if (!ppDS) {
        return DSERR_INVALIDPARAM;
    }
    auto* ds = new SdlDirectSound();
    ds->init_audio();
    *ppDS = ds;
    return DS_OK;
}

HMMIO WINAPI mmioOpenA(LPSTR szFilename, LPMMIOINFO lpmmioinfo, DWORD /*dwOpenFlags*/) {
    auto* s = new MmioStream();

    if (lpmmioinfo && lpmmioinfo->fccIOProc == FOURCC_MEM) {
        if (!lpmmioinfo->pchBuffer || lpmmioinfo->cchBuffer <= 0) {
            delete s;
            return nullptr;
        }
        s->data = reinterpret_cast<const std::uint8_t*>(lpmmioinfo->pchBuffer);
        s->size = static_cast<std::size_t>(lpmmioinfo->cchBuffer);
        s->pos = 0;
        return static_cast<HMMIO>(s);
    }

    if (!szFilename || szFilename[0] == '\0') {
        delete s;
        return nullptr;
    }

    std::string path(szFilename);
    for (char& ch : path) {
        if (ch == '\\') ch = '/';
    }
    std::FILE* fp = std::fopen(path.c_str(), "rb");
    if (!fp) {
        delete s;
        return nullptr;
    }
    std::fseek(fp, 0, SEEK_END);
    const long len = std::ftell(fp);
    std::fseek(fp, 0, SEEK_SET);
    if (len < 0) {
        std::fclose(fp);
        delete s;
        return nullptr;
    }
    s->owned_data.resize(static_cast<std::size_t>(len));
    if (len > 0) {
        const std::size_t got = std::fread(s->owned_data.data(), 1u, static_cast<std::size_t>(len), fp);
        s->owned_data.resize(got);
    }
    std::fclose(fp);
    s->data = s->owned_data.data();
    s->size = s->owned_data.size();
    s->pos = 0;
    return static_cast<HMMIO>(s);
}

MMRESULT WINAPI mmioClose(HMMIO hmmio, UINT /*wFlags*/) {
    if (!hmmio) {
        return MMIOERR_CANNOTCLOSE;
    }
    delete static_cast<MmioStream*>(hmmio);
    return MMSYSERR_NOERROR;
}

LONG WINAPI mmioRead(HMMIO hmmio, char* pch, LONG cch) {
    auto* s = static_cast<MmioStream*>(hmmio);
    if (!s || !pch || cch < 0) {
        return -1;
    }
    const std::size_t avail = (s->pos < s->size) ? (s->size - s->pos) : 0u;
    const std::size_t to_read = std::min(avail, static_cast<std::size_t>(cch));
    if (to_read > 0) {
        std::memcpy(pch, s->data + s->pos, to_read);
        s->pos += to_read;
    }
    return static_cast<LONG>(to_read);
}

LONG WINAPI mmioSeek(HMMIO hmmio, LONG lOffset, int iOrigin) {
    auto* s = static_cast<MmioStream*>(hmmio);
    if (!s) {
        return -1;
    }
    std::int64_t target = 0;
    if (iOrigin == SEEK_SET) {
        target = lOffset;
    } else if (iOrigin == SEEK_CUR) {
        target = static_cast<std::int64_t>(s->pos) + lOffset;
    } else if (iOrigin == SEEK_END) {
        target = static_cast<std::int64_t>(s->size) + lOffset;
    } else {
        return -1;
    }
    if (target < 0 || static_cast<std::size_t>(target) > s->size) {
        return -1;
    }
    s->pos = static_cast<std::size_t>(target);
    return static_cast<LONG>(s->pos);
}

MMRESULT WINAPI mmioDescend(HMMIO hmmio, LPMMCKINFO lpck, const MMCKINFO* lpckParent, UINT wFlags) {
    auto* s = static_cast<MmioStream*>(hmmio);
    if (!s || !lpck) {
        return MMIOERR_CHUNKNOTFOUND;
    }

    const std::size_t limit = lpckParent
        ? std::min(s->size, static_cast<std::size_t>(lpckParent->dwDataOffset) +
                            static_cast<std::size_t>(lpckParent->cksize))
        : s->size;

    const bool find_riff  = (wFlags & MMIO_FINDRIFF) != 0;
    const bool find_list  = (wFlags & MMIO_FINDLIST) != 0;
    const bool find_chunk = (wFlags & MMIO_FINDCHUNK) != 0;
    const FOURCC target_ckid = find_riff ? FOURCC_RIFF : (find_list ? FOURCC_LIST : lpck->ckid);
    const FOURCC target_fcc  = lpck->fccType;

    while (s->pos + 8u <= limit) {
        DWORD ckid = 0;
        DWORD cksize = 0;
        if (!mmio_read_u32_le(s, ckid) || !mmio_read_u32_le(s, cksize)) {
            return MMIOERR_CHUNKNOTFOUND;
        }
        const std::size_t data_offset = s->pos;
        FOURCC fcc_type = 0;
        const bool is_container = (ckid == FOURCC_RIFF || ckid == FOURCC_LIST);
        if (is_container) {
            if (s->pos + 4u > limit || !mmio_read_u32_le(s, fcc_type)) {
                return MMIOERR_CHUNKNOTFOUND;
            }
        }

        bool match = false;
        if (!find_riff && !find_list && !find_chunk) {
            match = true;
        } else if (find_riff || find_list) {
            match = (ckid == target_ckid) && (target_fcc == 0 || fcc_type == target_fcc);
        } else {
            match = (ckid == target_ckid);
        }

        if (match) {
            lpck->ckid = ckid;
            lpck->cksize = cksize;
            lpck->fccType = fcc_type;
            lpck->dwDataOffset = static_cast<DWORD>(data_offset);
            lpck->dwFlags = 0;
            return MMSYSERR_NOERROR;
        }

        // Skip to next word-aligned sibling chunk
        const std::size_t padded = static_cast<std::size_t>(cksize) + (cksize & 1u);
        if (data_offset + padded > limit) {
            break;
        }
        s->pos = data_offset + padded;
    }

    return MMIOERR_CHUNKNOTFOUND;
}

MMRESULT WINAPI mmioAscend(HMMIO hmmio, LPMMCKINFO lpck, UINT /*wFlags*/) {
    auto* s = static_cast<MmioStream*>(hmmio);
    if (!s || !lpck) {
        return MMIOERR_CANNOTSEEK;
    }
    const std::size_t next = static_cast<std::size_t>(lpck->dwDataOffset) +
                             static_cast<std::size_t>(lpck->cksize) +
                             (lpck->cksize & 1u);
    s->pos = std::min(next, s->size);
    return MMSYSERR_NOERROR;
}

FOURCC WINAPI mmioStringToFOURCCA(LPCSTR sz, UINT /*wFlags*/) {
    if (!sz) {
        return 0;
    }
    char c[4] = {' ', ' ', ' ', ' '};
    for (int i = 0; i < 4 && sz[i] != '\0'; ++i) {
        c[i] = sz[i];
    }
    return mmioFOURCC(c[0], c[1], c[2], c[3]);
}

#endif // !_WIN32
