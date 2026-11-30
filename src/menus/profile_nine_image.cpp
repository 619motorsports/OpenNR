#include "../graphics/main_bitmap.h"
#include "application_profile.h"
#include "layout_slider.h"
#include "view_manager.h"

namespace nr2003::menus {
using pump_detail::field;

extern "C" std::int64_t __cdecl ftol_006c5018();
extern "C" const float main_x87_literal_006ee4d0;

// NR2003.exe 00614750..00614A29.
__declspec(noinline) void *__fastcall
initialize_nine_image_view_00614750(void *view, void *, const char *,
                                    std::uint32_t) {
  struct Capture {
    void *view;
    const char *name;
    void **last;
    void *a;
    void *b;
    void *c;
    void *first_raw;
    void *second_raw;
    std::uint32_t first_height, order;
    std::uint8_t flags[7];
  };
  volatile Capture saved;
  saved.view = view;
  initialize_view_resource_base_00614fd0(saved.view, nullptr, 0, 0, 0, 0, 0, 0);
  __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.order, eax
  }
  field<std::uint32_t>(saved.view, 0x47) = 0;
  field<std::uint32_t>(saved.view, 0x4B) = 0;
  field<void *const *>(saved.view, 0) = nine_image_view_table_006fa440;
  set_view_resource_order_006151b0(saved.view, nullptr, saved.order);
  __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.name, eax
  }
  auto *bytes = static_cast<std::uint8_t *>(saved.view);
  field<std::uint8_t>(saved.view, 0x87) = 0;
  saved.flags[0] = load_profile_image_006146a0(
      saved.view, nullptr, reinterpret_cast<void **>(bytes + 0x4F), nullptr,
      saved.name, 0x30);
  std::uint8_t result = load_profile_image_006146a0(
      saved.view, nullptr, reinterpret_cast<void **>(bytes + 0x53),
      reinterpret_cast<void **>(bytes + 0x57), saved.name, 0x31);
  // Native stores replace only the low byte of each actual incoming word.
  __asm {
        mov al, result
        mov byte ptr [ebp+0Ch], al
  }
  result = load_profile_image_006146a0(saved.view, nullptr,
                                       reinterpret_cast<void **>(bytes + 0x5B),
                                       nullptr, saved.name, 0x32);
  __asm {
        mov al, result
        mov byte ptr [ebp+8], al
  }
  saved.flags[1] = load_profile_image_006146a0(
      saved.view, nullptr, reinterpret_cast<void **>(bytes + 0x5F),
      reinterpret_cast<void **>(bytes + 0x63), saved.name, 0x33);
  saved.flags[2] = load_profile_image_006146a0(
      saved.view, nullptr, reinterpret_cast<void **>(bytes + 0x67), nullptr,
      saved.name, 0x34);
  saved.flags[3] = load_profile_image_006146a0(
      saved.view, nullptr, reinterpret_cast<void **>(bytes + 0x6B),
      reinterpret_cast<void **>(bytes + 0x6F), saved.name, 0x35);
  saved.flags[4] = load_profile_image_006146a0(
      saved.view, nullptr, reinterpret_cast<void **>(bytes + 0x73), nullptr,
      saved.name, 0x36);
  saved.flags[5] = load_profile_image_006146a0(
      saved.view, nullptr, reinterpret_cast<void **>(bytes + 0x77),
      reinterpret_cast<void **>(bytes + 0x7B), saved.name, 0x37);
  saved.last = reinterpret_cast<void **>(bytes + 0x7F);
  saved.flags[6] = load_profile_image_006146a0(
      saved.view, nullptr, saved.last, reinterpret_cast<void **>(bytes + 0x83),
      saved.name, 0x38);
  bool complete = saved.flags[0] != 0;
  if (complete) {
    __asm {
        mov al, byte ptr [ebp+0Ch]
        mov result, al
    }
    complete = result != 0;
  }
  if (complete) {
    __asm {
        mov al, byte ptr [ebp+8]
        mov result, al
    }
    complete = result != 0;
  }
  if (complete)
    complete = saved.flags[1] != 0;
  if (complete)
    complete = saved.flags[2] != 0;
  if (complete)
    complete = saved.flags[3] != 0;
  if (complete)
    complete = saved.flags[4] != 0;
  if (complete)
    complete = saved.flags[5] != 0;
  if (complete)
    complete = saved.flags[6] != 0;
  field<std::uint8_t>(saved.view, 0x87) = complete;
  if (!complete)
    return saved.view;

  saved.a = field<void *>(saved.view, 0x53);
  saved.b = field<void *>(saved.view, 0x4F);
  // The native scratch words now replace both incoming arguments in full.
  __asm {
        mov eax, saved.a
        mov dword ptr [ebp+8], eax
  }
  saved.first_raw = field<void *>(saved.a, 0xC);
  saved.second_raw = field<void *>(saved.b, 0xC);
  auto height = bitmap_height_0061a8d0(saved.first_raw);
  __asm {
        mov eax, height
        mov dword ptr [ebp+0Ch], eax
  }
  height = bitmap_height_0061a8d0(saved.second_raw);
  __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.first_height, eax
  }
  if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

  saved.c = field<void *>(saved.view, 0x5B);
  saved.second_raw = field<void *>(saved.b, 0xC);
  saved.first_raw = field<void *>(saved.c, 0xC);
  height = bitmap_height_0061a8d0(saved.first_raw);
  __asm {
        mov eax, height
        mov dword ptr [ebp+0Ch], eax
  }
  height = bitmap_height_0061a8d0(saved.second_raw);
  __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.first_height, eax
  }
  if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

  __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.a, eax
  }
  saved.second_raw = field<void *>(saved.c, 0xC);
  saved.first_raw = field<void *>(saved.a, 0xC);
  saved.first_height = bitmap_height_0061a8d0(saved.first_raw);
  height = bitmap_height_0061a8d0(saved.second_raw);
  if (height != saved.first_height)
    field<std::uint8_t>(saved.view, 0x87) = 0;

  saved.a = *reinterpret_cast<void *volatile *>(saved.last);
  saved.b = field<void *>(saved.view, 0x77);
  saved.first_raw = field<void *>(saved.a, 0xC);
  saved.second_raw = field<void *>(saved.b, 0xC);
  height = bitmap_height_0061a8d0(saved.first_raw);
  __asm {
        mov eax, height
        mov dword ptr [ebp+0Ch], eax
  }
  height = bitmap_height_0061a8d0(saved.second_raw);
  __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.first_height, eax
  }
  if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

  saved.c = field<void *>(saved.view, 0x5F);
  saved.second_raw = field<void *>(saved.b, 0xC);
  saved.first_raw = field<void *>(saved.c, 0xC);
  height = bitmap_height_0061a8d0(saved.first_raw);
  __asm {
        mov eax, height
        mov dword ptr [ebp+0Ch], eax
  }
  height = bitmap_height_0061a8d0(saved.second_raw);
  __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.first_height, eax
  }
  if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

  saved.first_raw = field<void *>(saved.a, 0xC);
  saved.second_raw = field<void *>(saved.c, 0xC);
  saved.first_height = bitmap_height_0061a8d0(saved.first_raw);
  height = bitmap_height_0061a8d0(saved.second_raw);
  if (height != saved.first_height)
    field<std::uint8_t>(saved.view, 0x87) = 0;

  saved.a = field<void *>(saved.view, 0x6B);
  saved.b = field<void *>(saved.view, 0x73);
  saved.first_raw = field<void *>(saved.a, 0xC);
  saved.second_raw = field<void *>(saved.b, 0xC);
  height = bitmap_height_0061a8d0(saved.first_raw);
  __asm {
        mov eax, height
        mov dword ptr [ebp+0Ch], eax
  }
  height = bitmap_height_0061a8d0(saved.second_raw);
  __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.first_height, eax
  }
  if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

  saved.c = field<void *>(saved.view, 0x67);
  saved.second_raw = field<void *>(saved.b, 0xC);
  saved.first_raw = field<void *>(saved.c, 0xC);
  height = bitmap_height_0061a8d0(saved.first_raw);
  __asm {
        mov eax, height
        mov dword ptr [ebp+0Ch], eax
  }
  height = bitmap_height_0061a8d0(saved.second_raw);
  __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.first_height, eax
  }
  if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

  saved.first_raw = field<void *>(saved.a, 0xC);
  saved.second_raw = field<void *>(saved.c, 0xC);
  saved.first_height = bitmap_height_0061a8d0(saved.first_raw);
  height = bitmap_height_0061a8d0(saved.second_raw);
  if (height != saved.first_height)
    field<std::uint8_t>(saved.view, 0x87) = 0;
  return saved.view;
}

// Main [00614A30, 00614B48). Each resource is on the stack before the
// manager lookup; its release consumes that same word.
__declspec(naked) void __fastcall dispose_nine_image_view_00614a30(void *,
                                                                   void *) {
  __asm {
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 57h]
        mov dword ptr [esi], offset nine_image_view_table_006fa440
        test eax, eax
        je bitmap_63
        push eax
        call release_slider_bitmap_0061aa10
        add esp, 4
    bitmap_63:
        mov eax, dword ptr [esi + 63h]
        test eax, eax
        je bitmap_6f
        push eax
        call release_slider_bitmap_0061aa10
        add esp, 4
    bitmap_6f:
        mov eax, dword ptr [esi + 6Fh]
        test eax, eax
        je bitmap_7b
        push eax
        call release_slider_bitmap_0061aa10
        add esp, 4
    bitmap_7b:
        mov eax, dword ptr [esi + 7Bh]
        test eax, eax
        je bitmap_83
        push eax
        call release_slider_bitmap_0061aa10
        add esp, 4
    bitmap_83:
        mov eax, dword ptr [esi + 83h]
        test eax, eax
        je resource_4f
        push eax
        call release_slider_bitmap_0061aa10
        add esp, 4

    resource_4f:
        mov eax, dword ptr [esi + 4Fh]
        test eax, eax
        je resource_53
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
    resource_53:
        mov eax, dword ptr [esi + 53h]
        test eax, eax
        je resource_5b
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
    resource_5b:
        mov eax, dword ptr [esi + 5Bh]
        test eax, eax
        je resource_5f
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
    resource_5f:
        mov eax, dword ptr [esi + 5Fh]
        test eax, eax
        je resource_67
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
    resource_67:
        mov eax, dword ptr [esi + 67h]
        test eax, eax
        je resource_6b
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
    resource_6b:
        mov eax, dword ptr [esi + 6Bh]
        test eax, eax
        je resource_73
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
    resource_73:
        mov eax, dword ptr [esi + 73h]
        test eax, eax
        je resource_77
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
    resource_77:
        mov eax, dword ptr [esi + 77h]
        test eax, eax
        je resource_7f
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
    resource_7f:
        mov eax, dword ptr [esi + 7Fh]
        test eax, eax
        je dispose_base
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
    dispose_base:
        mov ecx, esi
        pop esi
        jmp dispose_linked_view_resource_00614680
  }
}

// Main [00614F90, 00614FB2). Forward EDX and read the caller's flag byte
// only after disposal.
__declspec(naked) void *__fastcall
destroy_nine_image_view_00614f90(void *, void *, std::uint32_t) {
  __asm {
        push esi
        mov esi, ecx
        call dispose_nine_image_view_00614a30
        test byte ptr [esp + 8], 1
        je return_view
        test esi, esi
        je return_view
        push esi
        call mem_free_005cfccc
        add esp, 4
    return_view:
        mov eax, esi
        pop esi
        ret 4
  }
}

namespace {
__declspec(naked) std::uint8_t __fastcall
nine_image_entry_26_00614f50(void *, void *, std::uint32_t, std::uint32_t,
                             std::uint32_t) {
  __asm {
        _emit 0x32 // XOR AL, AL (32 C0)
        _emit 0xC0
        ret 0Ch
  }
}

__declspec(naked) std::uint8_t __fastcall
nine_image_entry_27_00614f60(void *, void *, std::uint32_t, std::uint32_t,
                             std::uint32_t) {
  __asm {
        _emit 0x32 // XOR AL, AL (32 C0)
        _emit 0xC0
        ret 0Ch
  }
}

__declspec(naked) std::uint8_t __fastcall nine_image_entry_31_00614f70(void *,
                                                                       void *) {
  __asm {
        mov al, 1
        _emit 0xC3
  }
}

__declspec(naked) std::uint8_t __fastcall nine_image_ready_00614f80(void *,
                                                                    void *) {
  __asm {
        mov al, byte ptr [ecx + 87h]
        _emit 0xC3
  }
}

__declspec(naked) void *__fastcall get_nine_image_raw_bitmap_00614fc0(void *,
                                                                      void *) {
  __asm {
        mov eax, dword ptr [ecx + 0Ch]
        _emit 0xC3
  }
}

// Main [00614E80, 00614F0E). The color copy builds an argument in place
// for the bitmap's virtual +8 call.
__declspec(naked) void __cdecl
draw_nine_image_tile_00614e80(void *, std::int32_t, std::int32_t, std::int32_t,
                              std::int32_t, std::uint32_t) {
  __asm {
        sub esp, 8
        fild dword ptr [esp + 10h]
        push esi
        mov esi, dword ptr [esp + 10h]
        push edi
        push esi
        fstp dword ptr [esp + 10h]
        fild dword ptr [esp + 20h]
        fstp dword ptr [esp + 0Ch]
        call bitmap_width_0061a8c0
        mov dword ptr [esp + 1Ch], eax
        push esi
        fild dword ptr [esp + 20h]
        fild dword ptr [esp + 28h]
        fdiv st, st(1)
        fstp dword ptr [esp + 1Ch]
        fstp st(0)
        fild dword ptr [esp + 2Ch]
        fstp dword ptr [esp + 24h]
        call bitmap_height_0061a8d0
        mov dword ptr [esp + 20h], eax
        mov ecx, dword ptr [esp + 1Ch]
        fild dword ptr [esp + 20h]
        add esp, 8
        mov edi, dword ptr [esi]
        lea edx, [esp + 28h]
        fdivr dword ptr [esp + 1Ch]
        push 0
        push 0
        push 0
        push 0
        push 0
        fstp dword ptr [esp + 2Ch]
        mov eax, dword ptr [esp + 2Ch]
        push eax
        push ecx
        push ecx
        mov ecx, esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax, dword ptr [esp + 28h]
        mov ecx, dword ptr [esp + 2Ch]
        push eax
        push ecx
        push 0
        mov ecx, esi
        call dword ptr [edi + 8]
        pop edi
        pop esi
        add esp, 8
        ret
  }
}

// Main [00614B50, 00614E79). Keep the native x87 and caller-home writes;
// the oldest pending dimension argument becomes the shared tile color word.
__declspec(naked) void __fastcall
draw_nine_image_view_00614b50(void *, void *, std::uint32_t, std::uint32_t) {
  __asm {
        sub esp, 34h
        push ebx
        push ebp
        push esi
        mov esi, ecx
        push edi
        mov al, byte ptr [esi + 87h]
        test al, al
        je draw_done
        lea eax, [esi + 8]
        mov ebx, dword ptr [esi + 8]
        mov ecx, dword ptr [eax + 4]
        mov dword ptr [esp + 38h], ecx
        mov edi, dword ptr [eax + 8]
        mov ebp, dword ptr [eax + 0Ch]
        call get_view_manager_0060ebc0
        mov edx, dword ptr [eax + 16h]
        mov dword ptr [esp + 14h], edx
        call get_view_manager_0060ebc0
        mov eax, dword ptr [eax + 1Ah]
        mov dword ptr [esp + 18h], eax
        mov eax, dword ptr [esi + 77h]
        mov ecx, dword ptr [eax + 0Ch]
        push ecx
        call bitmap_width_0061a8c0
        mov dword ptr [esp + 34h], eax
        fild dword ptr [esp + 34h]
        fmul dword ptr [esp + 18h]
        call ftol_006c5018
        mov dword ptr [esp + 14h], eax
        mov eax, dword ptr [esi + 5Fh]
        mov edx, dword ptr [eax + 0Ch]
        push edx
        call bitmap_width_0061a8c0
        mov dword ptr [esp + 38h], eax
        fild dword ptr [esp + 38h]
        fmul dword ptr [esp + 1Ch]
        call ftol_006c5018
        sub edi, ebx
        mov dword ptr [esp + 24h], eax
        inc edi
        mov dword ptr [esp + 38h], edi
        fild dword ptr [esp + 38h]
        fmul dword ptr [esp + 1Ch]
        call ftol_006c5018
        mov edi, eax
        mov eax, dword ptr [esp + 50h]
        mov edx, dword ptr [esp + 24h]
        add ebx, eax
        mov ecx, dword ptr [esp + 18h]
        mov dword ptr [esp + 38h], ebx
        fild dword ptr [esp + 38h]
        sub edi, edx
        sub edi, ecx
        fmul dword ptr [esp + 1Ch]
        call ftol_006c5018
        mov ecx, dword ptr [esp + 18h]
        mov dword ptr [esp + 2Ch], eax
        add eax, ecx
        mov dword ptr [esp + 38h], eax
        add eax, edi
        mov dword ptr [esp + 30h], eax
        mov eax, dword ptr [esi + 53h]
        mov edx, dword ptr [eax + 0Ch]
        push edx
        call bitmap_height_0061a8d0
        mov dword ptr [esp + 38h], eax
        fild dword ptr [esp + 38h]
        fmul dword ptr [esp + 24h]
        call ftol_006c5018
        mov ebx, eax
        mov eax, dword ptr [esi + 6Bh]
        mov dword ptr [esp + 2Ch], ebx
        mov eax, dword ptr [eax + 0Ch]
        push eax
        call bitmap_height_0061a8d0
        mov dword ptr [esp + 3Ch], eax
        fild dword ptr [esp + 3Ch]
        fmul dword ptr [esp + 28h]
        call ftol_006c5018
        mov dword ptr [esp + 24h], eax
        mov eax, dword ptr [esp + 48h]
        sub ebp, eax
        inc ebp
        mov dword ptr [esp + 3Ch], ebp
        fild dword ptr [esp + 3Ch]
        fmul dword ptr [esp + 28h]
        call ftol_006c5018
        mov ecx, dword ptr [esp + 24h]
        mov ebp, eax
        mov edx, dword ptr [esp + 48h]
        sub ebp, ecx
        mov ecx, dword ptr [esp + 5Ch]
        sub ebp, ebx
        add edx, ecx
        mov dword ptr [esp + 58h], edx
        fild dword ptr [esp + 58h]
        fmul dword ptr [esp + 28h]
        call ftol_006c5018
        fld dword ptr [esi + 32h]
        add ebx, eax
        mov dword ptr [esp + 58h], eax
        fmul dword ptr [main_x87_literal_006ee4d0]
        mov dword ptr [esp + 3Ch], ebx
        add ebx, ebp
        mov dword ptr [esp + 28h], ebx
        call ftol_006c5018
        add esp, 0Ch
        mov ecx, dword ptr [esp + 4Ch]
        mov bl, al
        mov edx, dword ptr [esp + 34h]
        mov eax, esp
        mov byte ptr [eax], bl
        mov byte ptr [eax + 1], bl
        mov byte ptr [eax + 2], bl
        mov byte ptr [eax + 3], bl
        mov eax, dword ptr [esp + 24h]
        push eax
        push edi
        push ecx
        mov ecx, dword ptr [esi + 53h]
        push edx
        call get_nine_image_raw_bitmap_00614fc0
        push eax
        call draw_nine_image_tile_00614e80
        add esp, 14h

        mov ecx, dword ptr [esp + 1Ch]
        mov edx, dword ptr [esp + 34h]
        mov eax, esp
        mov byte ptr [eax], bl
        mov byte ptr [eax + 1], bl
        mov byte ptr [eax + 2], bl
        mov byte ptr [eax + 3], bl
        mov eax, dword ptr [esp + 18h]
        push eax
        push edi
        push ecx
        mov ecx, dword ptr [esi + 6Bh]
        push edx
        call get_nine_image_raw_bitmap_00614fc0
        push eax
        call draw_nine_image_tile_00614e80

        mov ecx, dword ptr [esp + 44h]
        add esp, 14h
        mov edx, dword ptr [esp + 28h]
        mov eax, esp
        push ebp
        mov byte ptr [eax], bl
        mov byte ptr [eax + 1], bl
        mov byte ptr [eax + 2], bl
        mov byte ptr [eax + 3], bl
        mov eax, dword ptr [esp + 18h]
        push eax
        push ecx
        mov ecx, dword ptr [esi + 77h]
        push edx
        call get_nine_image_raw_bitmap_00614fc0
        push eax
        call draw_nine_image_tile_00614e80

        mov ecx, dword ptr [esp + 44h]
        add esp, 14h
        mov eax, esp
        push ebp
        mov byte ptr [eax], bl
        mov byte ptr [eax + 1], bl
        mov byte ptr [eax + 2], bl
        mov byte ptr [eax + 3], bl
        mov eax, dword ptr [esp + 24h]
        push eax
        push ecx
        mov edx, dword ptr [esp + 38h]
        mov ecx, dword ptr [esi + 5Fh]
        push edx
        call get_nine_image_raw_bitmap_00614fc0
        push eax
        call draw_nine_image_tile_00614e80

        mov ecx, dword ptr [esp + 28h]
        add esp, 14h
        mov edx, dword ptr [esp + 4Ch]
        mov eax, esp
        mov byte ptr [eax], bl
        mov byte ptr [eax + 1], bl
        mov byte ptr [eax + 2], bl
        mov byte ptr [eax + 3], bl
        mov eax, dword ptr [esp + 24h]
        push eax
        mov eax, dword ptr [esp + 2Ch]
        push ecx
        mov ecx, dword ptr [esi + 4Fh]
        push edx
        push eax
        call get_nine_image_raw_bitmap_00614fc0
        push eax
        call draw_nine_image_tile_00614e80

        mov ecx, dword ptr [esp + 38h]
        mov edx, dword ptr [esp + 34h]
        add esp, 14h
        mov eax, esp
        push ecx
        mov ecx, dword ptr [esp + 30h]
        mov byte ptr [eax], bl
        mov byte ptr [eax + 1], bl
        mov byte ptr [eax + 2], bl
        mov byte ptr [eax + 3], bl
        mov eax, dword ptr [esp + 50h]
        push edx
        push eax
        push ecx
        mov ecx, dword ptr [esi + 5Bh]
        call get_nine_image_raw_bitmap_00614fc0
        push eax
        call draw_nine_image_tile_00614e80

        mov edx, dword ptr [esp + 2Ch]
        mov ecx, dword ptr [esp + 30h]
        add esp, 14h
        mov eax, esp
        push edx
        mov edx, dword ptr [esp + 2Ch]
        mov byte ptr [eax], bl
        mov byte ptr [eax + 1], bl
        mov byte ptr [eax + 2], bl
        mov byte ptr [eax + 3], bl
        mov eax, dword ptr [esp + 18h]
        push eax
        push ecx
        mov ecx, dword ptr [esi + 73h]
        push edx
        call get_nine_image_raw_bitmap_00614fc0
        push eax
        call draw_nine_image_tile_00614e80

        mov ecx, dword ptr [esp + 34h]
        add esp, 14h
        mov edx, dword ptr [esp + 1Ch]
        mov eax, esp
        mov byte ptr [eax], bl
        mov byte ptr [eax + 1], bl
        mov byte ptr [eax + 2], bl
        mov byte ptr [eax + 3], bl
        mov eax, dword ptr [esp + 18h]
        push eax
        mov eax, dword ptr [esp + 30h]
        push ecx
        mov ecx, dword ptr [esi + 67h]
        push edx
        push eax
        call get_nine_image_raw_bitmap_00614fc0
        push eax
        call draw_nine_image_tile_00614e80
        add esp, 14h

        mov eax, esp
        mov byte ptr [eax], bl
        mov ecx, dword ptr [esp + 30h]
        mov edx, dword ptr [esp + 34h]
        push ebp
        push edi
        push ecx
        mov ecx, dword ptr [esi + 7Fh]
        push edx
        mov byte ptr [eax + 1], bl
        mov byte ptr [eax + 2], bl
        mov byte ptr [eax + 3], bl
        call get_nine_image_raw_bitmap_00614fc0
        push eax
        call draw_nine_image_tile_00614e80
        add esp, 18h
    draw_done:
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 34h
        ret 8
  }
}
} // namespace

// Main [006FA440, 006FA4C0).
void *const nine_image_view_table_006fa440[32] = {
    reinterpret_cast<void *>(nine_image_ready_00614f80),
    reinterpret_cast<void *>(destroy_nine_image_view_00614f90),
    reinterpret_cast<void *>(invalidate_view_resource_006150b0),
    reinterpret_cast<void *>(set_view_resource_order_006151b0),
    reinterpret_cast<void *>(view_resource_order_005fc7d0),
    reinterpret_cast<void *>(hide_view_resource_006151e0),
    reinterpret_cast<void *>(show_view_resource_00615200),
    reinterpret_cast<void *>(move_view_resource_006150d0),
    reinterpret_cast<void *>(view_resource_notify_005fc7e0),
    reinterpret_cast<void *>(resize_view_resource_00615140),
    reinterpret_cast<void *>(view_resource_live_005fc7f0),
    reinterpret_cast<void *>(view_resource_entry_11_005fc820),
    reinterpret_cast<void *>(view_resource_entry_12_005fc810),
    reinterpret_cast<void *>(view_resource_entry_13_005fc830),
    reinterpret_cast<void *>(view_resource_entry_14_005fc850),
    reinterpret_cast<void *>(view_resource_entry_15_005fc840),
    reinterpret_cast<void *>(view_resource_entry_16_005fc860),
    reinterpret_cast<void *>(view_resource_entry_17_005fc870),
    reinterpret_cast<void *>(view_resource_entry_18_005fc880),
    reinterpret_cast<void *>(view_resource_entry_19_005fc890),
    reinterpret_cast<void *>(view_resource_entry_20_005fc8a0),
    reinterpret_cast<void *>(draw_nine_image_view_00614b50),
    reinterpret_cast<void *>(view_resource_contains_005fc8b0),
    reinterpret_cast<void *>(attach_view_resource_registry_00615220),
    reinterpret_cast<void *>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void *>(view_resource_entry_25_005fc900),
    reinterpret_cast<void *>(nine_image_entry_26_00614f50),
    reinterpret_cast<void *>(nine_image_entry_27_00614f60),
    reinterpret_cast<void *>(view_resource_entry_28_005fc910),
    reinterpret_cast<void *>(linked_view_entry_29_00614f10),
    reinterpret_cast<void *>(view_resource_entry_30_005fc920),
    reinterpret_cast<void *>(nine_image_entry_31_00614f70),
};
} // namespace nr2003::menus
