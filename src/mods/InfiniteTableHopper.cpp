#include "InfiniteTableHopper.hpp"
#include "PlayerTracker.hpp"
uintptr_t InfiniteTableHopper::jmp_ret{ NULL };
bool InfiniteTableHopper::cheaton{ NULL };

// clang-format off
// only in clang/icl mode on x64, sorry

static naked void detour() {
    __asm {
        mov ecx, [rax+0x00001834] // ogcode
        cmp [PlayerTracker::playerid], 0 //change this to the char number obviously
        jne code

        cmp byte ptr [InfiniteTableHopper::cheaton], 1
        je retcode
        jmp code

        code:
        inc ecx
        retcode:
        jmp qword ptr [InfiniteTableHopper::jmp_ret]
    }
}

// clang-format on

void InfiniteTableHopper::init_check_box_info() {
    m_check_box_name = m_prefix_check_box_name + std::string(get_name());
    m_hot_key_name = m_prefix_hot_key_name + std::string(get_name());
}

std::optional<std::string> InfiniteTableHopper::on_initialize() {
    init_check_box_info();

    m_is_enabled = &InfiniteTableHopper::cheaton;
    m_on_page = Page_Nero;
    m_depends_on = { "PlayerTracker" };
    m_full_name_string = "Infinite Table Hopper";
    m_author_string = "SSSiyan";
    m_description_string = "Remove the limit on Table Hopper.";

    set_up_hotkey();

    auto base = g_framework->get_module().as<HMODULE>(); // note HMODULE
    auto addr = m_patterns_cache->find_addr(base, "8B 88 ? ? ? ? FF C1 48 85 C0 74 ? 89 88 ? ? ? ? 48 8B 5C 24 30");
    if (!addr) {
        return "Unable to find InfiniteTableHopper pattern.";
    }
    if (!install_new_detour(addr.value(), m_detour, &detour, &jmp_ret, 8)) {
        //  return a error string in case something goes wrong
        spdlog::error("[{}] failed to initialize", get_name());
        return "Failed to initialize InfiniteTableHopper";
    }

    return Mod::on_initialize();
}

//void InfiniteTableHopper::on_draw_ui() {}
