#include "application_profile.h"
#include "profile_layout.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 005FB8B0: leave both incoming registers for the installed callback.
__declspec(naked) void __fastcall invoke_cached_view_callback_005fb8b0(void *,
                                                                       void *) {
  __asm {
        mov eax, dword ptr [ecx + 0x1F]
        test eax, eax
        je short no_callback
        jmp eax
    no_callback:
        _emit 0xc3
  }
}

// Main 005FB8C0: adapt ECX and three caller stack words to cdecl.
__declspec(naked) void __fastcall
dispatch_cached_view_event_005fb8c0(void *, void *, void *, std::int32_t,
                                    std::uint32_t) {
  __asm {
        mov eax, dword ptr [esp + 0xC]
        mov edx, dword ptr [esp + 8]
        push eax
        mov eax, dword ptr [esp + 8]
        push edx
        push eax
        push ecx
        call dispatch_layout_event_0060dff0
        add esp, 0x10
        ret 0xC
  }
}

// Main 005FBC80 and 005FBC90: use the caller's stack object, not the incoming
// ECX.
__declspec(naked) void __fastcall
forward_cached_child_slot_4c_005fbc80(void *, void *, void *) {
  __asm {
        mov ecx, dword ptr [esp + 4]
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0x4C]
        ret 4
  }
}

__declspec(naked) void __fastcall
forward_cached_child_slot_50_005fbc90(void *, void *, void *) {
  __asm {
        mov ecx, dword ptr [esp + 4]
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0x50]
        ret 4
  }
}

// Main 005FBCB0.
void *__fastcall find_cached_view_control_005fbcb0(void *view, void *,
                                                   const char *name) {
  auto *record = find_layout_record_0060e070(field<void *>(view, 0x29), name);
  return record ? field<void *>(record, 0x46D) : nullptr;
}

// Main 005FC790: preserve the incoming registers and stack at the target entry.
__declspec(naked) std::uint32_t __fastcall
cached_view_code_005fc790(void *, void *, std::uint32_t) {
  __asm {
        jmp view_object_code_006136a0
  }
}

// Main 0061A510 and 0061A590.
__declspec(naked) void __fastcall profile_session_empty_hook_0061a510(void *,
                                                                      void *) {
  __asm {
        _emit 0xc3
  }
}

__declspec(naked) void __fastcall
set_profile_session_flag_0061a590(void *, void *, std::uint8_t) {
  __asm {
        mov al, byte ptr [esp + 4]
        mov byte ptr [ecx + 0x60], al
        ret 4
  }
}

// Main [006F8E40, 006F8E8C). The following zero is not a callback.
void *const cached_view_table_006f8e40[19] = {
    reinterpret_cast<void *>(view_object_ready_005fc770),
    reinterpret_cast<void *>(destroy_cached_view_005fc7a0),
    reinterpret_cast<void *>(invoke_cached_view_callback_005fb8b0),
    reinterpret_cast<void *>(view_object_idle_005fc780),
    reinterpret_cast<void *>(cached_view_code_005fc790),
    reinterpret_cast<void *>(enable_cached_view_005fb890),
    reinterpret_cast<void *>(disable_cached_view_005fb8a0),
    reinterpret_cast<void *>(notify_view_object_00613640),
    reinterpret_cast<void *>(forward_view_object_00613660),
    reinterpret_cast<void *>(move_view_object_00613670),
    reinterpret_cast<void *>(activate_cached_view_005fb8e0),
    reinterpret_cast<void *>(deactivate_cached_view_005fba20),
    reinterpret_cast<void *>(add_cached_view_child_005fbad0),
    reinterpret_cast<void *>(remove_cached_view_child_005fbc00),
    reinterpret_cast<void *>(delete_cached_view_child_005fbbd0),
    reinterpret_cast<void *>(find_cached_view_control_005fbcb0),
    reinterpret_cast<void *>(dispatch_cached_view_event_005fb8c0),
    reinterpret_cast<void *>(forward_cached_child_slot_4c_005fbc80),
    reinterpret_cast<void *>(forward_cached_child_slot_50_005fbc90)};

void *const session_view_table_006fa8b0[24] = {
    reinterpret_cast<void *>(view_object_ready_005fc770),
    reinterpret_cast<void *>(destroy_profile_session_0061a5a0),
    reinterpret_cast<void *>(invoke_cached_view_callback_005fb8b0),
    reinterpret_cast<void *>(update_profile_hover_00619ef0),
    reinterpret_cast<void *>(dispatch_profile_session_00619f20),
    reinterpret_cast<void *>(enter_profile_focus_00619dd0),
    reinterpret_cast<void *>(leave_profile_focus_00619df0),
    reinterpret_cast<void *>(notify_view_object_00613640),
    reinterpret_cast<void *>(forward_view_object_00613660),
    reinterpret_cast<void *>(move_view_object_00613670),
    reinterpret_cast<void *>(activate_cached_view_005fb8e0),
    reinterpret_cast<void *>(deactivate_cached_view_005fba20),
    reinterpret_cast<void *>(register_profile_child_00619e20),
    reinterpret_cast<void *>(remove_profile_child_00619e60),
    reinterpret_cast<void *>(delete_cached_view_child_005fbbd0),
    reinterpret_cast<void *>(find_cached_view_control_005fbcb0),
    reinterpret_cast<void *>(dispatch_cached_view_event_005fb8c0),
    reinterpret_cast<void *>(forward_cached_child_slot_4c_005fbc80),
    reinterpret_cast<void *>(forward_cached_child_slot_50_005fbc90),
    reinterpret_cast<void *>(profile_session_empty_hook_0061a510),
    reinterpret_cast<void *>(set_profile_focus_00619ec0),
    reinterpret_cast<void *>(set_profile_session_flag_0061a590),
    reinterpret_cast<void *>(set_profile_hover_00619e90),
    reinterpret_cast<void *>(select_profile_point_0061a330)};

// NR2003.exe 005FB780..005FB825.
__declspec(noinline) void *__fastcall
initialize_cached_view_005fb780(void *view, void *, void *) {
  struct Capture {
    void *view;
    void *cache;
    void *list;
  };
  volatile Capture saved;
  saved.view = view;
  __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.cache, eax
  }
  initialize_view_object_006134b0(saved.view, nullptr,
                                  field<void *>(saved.cache, 4));
  field<std::uint32_t>(saved.view, 0x1F) = 0;
  field<std::uint8_t>(saved.view, 0x23) = 0;
  field<std::uint8_t>(saved.view, 0x41) = 0;
  field<void *const *>(saved.view, 0) = cached_view_table_006f8e40;
  void *allocation;
  if (mem_allocate_005cfce4(&allocation, 0x10) && allocation) {
    saved.list = allocation;
    field<std::uint32_t>(saved.list, 0) = 0;
    field<std::uint32_t>(saved.list, 4) = 4;
    field<std::uint32_t>(saved.list, 8) = 4;
    if (!mem_allocate_005cfce4(
            reinterpret_cast<void **>(static_cast<std::uint8_t *>(saved.list) +
                                      0xC),
            0x10)) {
      field<void *>(saved.list, 0xC) = nullptr;
    }
    // Native success reloads this incoming word after both allocator callbacks.
    __asm {
            mov eax, dword ptr [ebp+8]
            mov saved.cache, eax
    }
  } else {
    saved.list = nullptr;
  }
  auto ready = field<std::uint8_t>(saved.view, 8);
  field<void *>(saved.view, 0x39) = saved.list;
  if (ready && saved.list) {
    auto left = field<std::uint32_t>(saved.cache, 8);
    auto middle = field<std::uint32_t>(saved.cache, 0x10);
    auto right = field<std::uint32_t>(saved.cache, 0xC);
    field<std::uint32_t>(saved.view, 0x2D) = left;
    left = field<std::uint32_t>(saved.cache, 0x14);
    field<std::uint32_t>(saved.view, 0x29) = middle;
    middle = field<std::uint32_t>(saved.cache, 0x18);
    field<std::uint32_t>(saved.view, 0x25) = right;
    field<std::uint32_t>(saved.view, 0x31) = left;
    field<std::uint32_t>(saved.view, 0x35) = middle;
  }
  return saved.view;
}

// NR2003.exe 00619D80..00619DB9.
__declspec(noinline) void *__fastcall
initialize_profile_session_00619d80(void *view, void *, void *cache) {
  struct Capture {
    void *view;
    void *cache;
  };
  volatile Capture saved;
  saved.cache = cache;
  saved.view = view;
  initialize_cached_view_005fb780(saved.view, nullptr, saved.cache);
  field<void *const *>(saved.view, 0) = session_view_table_006fa8b0;
  field<std::uint32_t>(saved.view, 0x42) = 0;
  field<std::uint32_t>(saved.view, 0x46) = 0;
  field<std::uint32_t>(saved.view, 0x4A) = 0;
  field<std::uint32_t>(saved.view, 0x4E) = 0;
  field<std::uint32_t>(saved.view, 0x52) = 0;
  field<std::uint32_t>(saved.view, 0x56) = 0;
  field<std::uint32_t>(saved.view, 0x5A) = 0;
  field<std::uint8_t>(saved.view, 0x5E) = 0;
  field<std::uint8_t>(saved.view, 0x5F) = 0;
  field<std::uint8_t>(saved.view, 0x60) = 1;
  return saved.view;
}

// NR2003.exe 00619CF0..00619D4F.
__declspec(noinline) void *__cdecl create_profile_session_00619cf0(void *) {
  struct Capture {
    void *cache;
    void *view;
  };
  volatile Capture saved;
  void *allocation;
  if (!mem_allocate_005cfce4(&allocation, 0x61) || !allocation)
    return nullptr;
  __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.cache, eax
  }
  saved.view =
      initialize_profile_session_00619d80(allocation, nullptr, saved.cache);
  if (!saved.view)
    return nullptr;
  if (field<std::uint8_t>(saved.view, 8) &&
      register_profile_session_0060eb00(saved.view)) {
    auto *header = field<void *>(saved.cache, 4);
    auto *background = field<void *>(header, 0x7C);
    field<void *>(background, 0x47) = saved.view;
    return saved.view;
  }
  auto *table = field<const volatile std::uintptr_t *>(saved.view, 0);
  reinterpret_cast<void(__thiscall *)(void *, std::uint32_t)>(table[1])(
      saved.view, 1);
  return nullptr;
}

// NR2003.exe 00619D50..00619D7D.
__declspec(noinline) void __cdecl run_profile_session_00619d50(void *cache) {
  struct Capture {
    void *cache;
    void *view;
  };
  volatile Capture saved;
  saved.cache = cache;
  saved.view = create_profile_session_00619cf0(saved.cache);
  if (saved.view) {
    enter_profile_session_0060e8b0();
    run_view_manager_0060e910();
    leave_profile_session_0060e8d0();
    release_view_resource_0060eb30(saved.view);
  }
}

// NR2003.exe 0060EB00..0060EB21.
__declspec(noinline) std::uint8_t __cdecl
register_profile_session_0060eb00(void *) {
  if (!get_view_manager_0060ebc0())
    return 0;
  struct Capture {
    void *view;
    ViewManager *manager;
  };
  volatile Capture saved;
  __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.view, eax
  }
  if (!saved.view) return 0;
  saved.manager = get_view_manager_0060ebc0();
  return register_view_resource_0060f910(saved.manager, nullptr, saved.view);
}

// NR2003.exe 0060E8B0..0060E8C2.
__declspec(noinline) void __cdecl enter_profile_session_0060e8b0() {
  if (get_view_manager_0060ebc0())
    field<std::uint8_t>(get_view_manager_0060ebc0(), 0x13) = 1;
}

// NR2003.exe 0060E8D0..0060E8E2.
__declspec(noinline) void __cdecl leave_profile_session_0060e8d0() {
  if (get_view_manager_0060ebc0())
    field<std::uint8_t>(get_view_manager_0060ebc0(), 0x13) = 0;
}
} // namespace nr2003::menus
