#include "FourStyleTableHopper.hpp"
#include "PlayerTracker.hpp"
uintptr_t FourStyleTableHopper::jmp_ret{ NULL };
uintptr_t FourStyleTableHopper::jmp_ret2{ NULL };
bool FourStyleTableHopper::cheaton{ NULL };

// clang-format off
// only in clang/icl mode on x64, sorry
#if 1
static naked void detour() { // right
    __asm {
        cmp [PlayerTracker::playerid], 0 //change this to the char number obviously
        jne code

        cmp byte ptr [FourStyleTableHopper::cheaton], 1
        je cheatcode

        code:
        mov r8d, 0x00000810
        jmp qword ptr [FourStyleTableHopper::jmp_ret]

        cheatcode:
        mov r8d, 0x00000813 // 16 is forward+right, kinda cool
        jmp qword ptr [FourStyleTableHopper::jmp_ret]
    }
}
static naked void detour2() { // left
    __asm {
        cmp [PlayerTracker::playerid], 0 //change this to the char number obviously
        jne code

        cmp byte ptr [FourStyleTableHopper::cheaton], 1
        je cheatcode

        code:
        mov r8d, 0x00000811
        jmp qword ptr [FourStyleTableHopper::jmp_ret2]

        cheatcode:
        mov r8d, 0x00000814
        jmp qword ptr [FourStyleTableHopper::jmp_ret2]
    }
}

#endif
// clang-format on

void FourStyleTableHopper::init_check_box_info() {
    m_check_box_name = m_prefix_check_box_name + std::string(get_name());
    m_hot_key_name = m_prefix_hot_key_name + std::string(get_name());
}

std::optional<std::string> FourStyleTableHopper::on_initialize() {
    init_check_box_info();

    m_is_enabled = &FourStyleTableHopper::cheaton;
    m_on_page = Page_Nero;
    m_depends_on = { "PlayerTracker" };
    m_full_name_string = "DMC4 Style Table Hopper";
    m_author_string = "SSSiyan";
    m_description_string = "Swap the first Table Hopper animation.";

    set_up_hotkey();

    auto base = g_framework->get_module().as<HMODULE>(); // note HMODULE
    auto addr = m_patterns_cache->find_addr(base, "41 B8 10 08 00 00 EB"); // right
    if (!addr) {
        return "Unable to find FourStyleTableHopper pattern 1.";
    }
    auto addr2 = m_patterns_cache->find_addr(base, "41 B8 11 08 00 00 E9 ? ? ? ? 41 B8 0F 08 00 00");
    if (!addr2) {
        return "Unable to find FourStyleTableHopper pattern 2.";
    }

#if 1
    if (!install_new_detour(addr.value(), m_detour, &detour, &jmp_ret, 6)) {
        //  return a error string in case something goes wrong
        spdlog::error("[{}] failed to initialize", get_name());
        return "Failed to initialize FourStyleTableHopper";
    }
    if (!install_new_detour(addr2.value(), m_detour2, &detour2, &jmp_ret2, 6)) {
        //  return a error string in case something goes wrong
        spdlog::error("[{}] failed to initialize", get_name());
        return "Failed to initialize FourStyleTableHopper";
    }
#endif
    //m_patch01 = Patch::create(addr.value()+2, { 0x13 }, false);
    //m_patch02 = Patch::create(addr2.value()+2, { 0x18 }, false);

    return Mod::on_initialize();
}

/*void FourStyleTableHopper::on_config_load(const utility::Config& cfg) {
    m_patch01->toggle(&FourStyleTableHopper::cheaton);
    m_patch02->toggle(&FourStyleTableHopper::cheaton);
}*/
