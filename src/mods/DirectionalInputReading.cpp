#include "DirectionalInputReading.hpp"
#include "PlayerTracker.hpp"
uintptr_t DirectionalInputReading::jmp_ret{ NULL };
bool DirectionalInputReading::cheaton{ NULL };

float DirectionalInputReading::directionalAngleMult = 0.25f;

// clang-format off
// only in clang/icl mode on x64, sorry
#if 1

static naked void detour() {
    __asm {
        movss xmm0, [rsi+0x10] // originalcode

        cmp byte ptr [DirectionalInputReading::cheaton], 0
        je retcode
        
        // cmp [PlayerTracker::playerid], 1 // dante
        // jne retcode

        cheatcode:
        mulss xmm0, [DirectionalInputReading::directionalAngleMult]
        retcode:
        jmp qword ptr [DirectionalInputReading::jmp_ret]
    }
}

#endif
// clang-format on

void DirectionalInputReading::init_check_box_info() {
    m_check_box_name = m_prefix_check_box_name + std::string(get_name());
    m_hot_key_name = m_prefix_hot_key_name + std::string(get_name());
}

std::optional<std::string> DirectionalInputReading::on_initialize() {
    init_check_box_info();

    m_is_enabled = &DirectionalInputReading::cheaton;
    m_on_page = Page_Mechanics;
    m_depends_on = { "PlayerTracker" };
    m_full_name_string = "Tighter Directional Input Reading";
    m_author_string = "SSSiyan";
    m_description_string = "In the vanilla game, some directional inputs such as Trick require you to hold towards the \"general direction\" of the enemy, disabling the possibility of precise positioning with moves like Trickster Dash / Sky Star. This mod sets these directional angle requirements to a quarter of what they were.";

    set_up_hotkey();

    auto base = g_framework->get_module().as<HMODULE>(); // note HMODULE
    auto addr = m_patterns_cache->find_addr(base, "F3 0F 10 46 10 0F 5A C0 48 85 C0 0F 84");
    if (!addr) {
        return "Unable to find DirectionalInputReading pattern.";
    }

#if 1
    if (!install_new_detour(addr.value(), m_detour, &detour, &jmp_ret, 5)) {
        //  return a error string in case something goes wrong
        spdlog::error("[{}] failed to initialize", get_name());
        return "Failed to initialize DirectionalInputReading";
    }
#endif
    //m_patch01 = Patch::create(addr.value()+2, { 0x13 }, false);
    //m_patch02 = Patch::create(addr2.value()+2, { 0x18 }, false);

    return Mod::on_initialize();
}

/*void DirectionalInputReading::on_config_load(const utility::Config& cfg) {
    m_patch01->toggle(&DirectionalInputReading::cheaton);
    m_patch02->toggle(&DirectionalInputReading::cheaton);
}*/
