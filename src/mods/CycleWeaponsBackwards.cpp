#include "CycleWeaponsBackwards.hpp"
#include "PlayerTracker.hpp"
uintptr_t CycleWeaponsBackwards::jmp_ret{ NULL };
uintptr_t CycleWeaponsBackwards::jmp_ret2{ NULL };
uintptr_t CycleWeaponsBackwards::jmp_ret3{ NULL };
bool CycleWeaponsBackwards::cheaton{ NULL };

// clang-format off
// only in clang/icl mode on x64, sorry
#if 1
static naked void detour() { // swords
    __asm {
        cmp [PlayerTracker::playerid], 1 //change this to the char number obviously
        jne originalcode

        cmp byte ptr [CycleWeaponsBackwards::cheaton], 0
        je originalcode

        cheatcode:
        mov ecx, [rdi+0x00001940]
        push rax
        mov rax, [rdi+0xef0] // app.PadInput
        test rax, rax
        je popcont
        test dword ptr [rax+0x98], 0x2000 // padButton, r3
        pop rax
        jne backward

        forward:
        inc ecx
        jmp retcode

        backward:
        dec ecx
        cmp ecx,-1
        jne retcode

        writemax:
        mov ecx,ebp
        dec ecx
        jmp retcode

        popcont:
        pop rax
        inc ecx
        jmp retcode

        originalcode:
        mov ecx, [rdi+0x00001940]
        inc ecx
        retcode:
        jmp qword ptr [CycleWeaponsBackwards::jmp_ret]
    }
}

static naked void detour2() { // guns
    __asm {
        cmp [PlayerTracker::playerid], 1 //change this to the char number obviously
        jne originalcode

        cmp byte ptr [CycleWeaponsBackwards::cheaton], 0
        je originalcode

        cheatcode:
        mov ecx, [rdi+0x00001944]
        push rax
        mov rax, [rdi+0xef0]
        test rax, rax
        je popcont
        test dword ptr [rax+0x98], 0x2000 // r3
        pop rax
        jne backward

        forward:
        inc ecx
        jmp retcode

        backward:
        dec ecx
        cmp ecx,-1
        jne retcode

        writemax:
        mov ecx,ebp
        dec ecx
        jmp retcode

        popcont:
        pop rax
        inc ecx
        jmp retcode

        originalcode:
        mov ecx, [rdi+0x00001944]
        inc ecx
        retcode:
        jmp qword ptr [CycleWeaponsBackwards::jmp_ret2]
    }
}

static naked void detour3() { // camera reset
    __asm {
        cmp [PlayerTracker::playerid], 1 //change this to the char number obviously
        jne originalcode

        cmp byte ptr [CycleWeaponsBackwards::cheaton], 1
        je retcode

        originalcode:
        mov byte ptr [rdi+0x00000804], 01
        retcode:
        jmp qword ptr [CycleWeaponsBackwards::jmp_ret3]
    }
}

#endif
// clang-format on

void CycleWeaponsBackwards::init_check_box_info() {
    m_check_box_name = m_prefix_check_box_name + std::string(get_name());
    m_hot_key_name = m_prefix_hot_key_name + std::string(get_name());
}

std::optional<std::string> CycleWeaponsBackwards::on_initialize() {
    init_check_box_info();

    m_is_enabled = &CycleWeaponsBackwards::cheaton;
    m_on_page = Page_DanteCheat;
    m_depends_on = { "PlayerTracker" };
    m_full_name_string = "Cycle Weapons Backwards While Holding R3";
    m_author_string = "SSSiyan";
    m_description_string = "Hold R3 while cycling weapons to cycle backwards. Disables Camera Reset (R3).";

    set_up_hotkey();

    auto base = g_framework->get_module().as<HMODULE>(); // note HMODULE
    auto addr = m_patterns_cache->find_addr(base, "8B 8F ? ? ? ? FF C1 89 8F ? ? ? ? 48 8B 43 50 48 39 70 18"); // swords
    if (!addr) {
        return "Unable to find CycleWeaponsBackwards pattern 1.";
    }
    auto addr2 = m_patterns_cache->find_addr(base, "8B 8F ? ? ? ? FF C1 89 8F ? ? ? ? 48 8B 43 50 48 83 78 18 00 0F 85 ? ? ? ? 85 ED"); // guns
    if (!addr2) {
        return "Unable to find CycleWeaponsBackwards pattern 2.";
    }
    auto addr3 = m_patterns_cache->find_addr(base, "C6 87 ? ? ? ? 01 48 8B 43 50 48 39 70 18 0F 85 ? ? ? ? 48 8B 97 D0 04 00 00 48 85 D2 0F 84 ? ? ? ? 48 8B 02 48 8B 48 E8 48 8B 41 10 48 8B CB FF D0 48 8B 4B 50 48 39 71 18 0F 85 ? ? ? ? 48 85 C0 0F 84 ? ? ? ? 48 8D 54 24 30 48 8B C8 E8 ? ? ? ? 48 8B 43 50 48 39 70 18 0F 85 ? ? ? ? F3 0F 10 44 24 34 F3 0F 11 87 ? ? ? ? 48 8B 43 50 48 39 70 18 0F 85 ? ? ? ? 89 B7 ? ? ? ?"); // camera reset
    if (!addr3) {
        return "Unable to find CycleWeaponsBackwards pattern 3.";
    }


#if 1
    if (!install_new_detour(addr.value(), m_detour, &detour, &jmp_ret, 8)) {
        //  return a error string in case something goes wrong
        spdlog::error("[{}] failed to initialize", get_name());
        return "Failed to initialize CycleWeaponsBackwards";
    }
    if (!install_new_detour(addr2.value(), m_detour2, &detour2, &jmp_ret2, 8)) {
        //  return a error string in case something goes wrong
        spdlog::error("[{}] failed to initialize", get_name());
        return "Failed to initialize CycleWeaponsBackwards 2";
    }
    if (!install_new_detour(addr3.value(), m_detour3, &detour3, &jmp_ret3, 7)) {
        //  return a error string in case something goes wrong
        spdlog::error("[{}] failed to initialize", get_name());
        return "Failed to initialize CycleWeaponsBackwards 3";
    }

#endif
    //m_patch01 = Patch::create(addr.value()+2, { 0x13 }, false);
    //m_patch02 = Patch::create(addr2.value()+2, { 0x18 }, false);

    return Mod::on_initialize();
}

/*void CycleWeaponsBackwards::on_config_load(const utility::Config& cfg) {
    m_patch01->toggle(&CycleWeaponsBackwards::cheaton);
    m_patch02->toggle(&CycleWeaponsBackwards::cheaton);
}*/
