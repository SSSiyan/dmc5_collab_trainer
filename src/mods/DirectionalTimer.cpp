#include "DirectionalTimer.hpp"
#include "PlayerTracker.hpp"
uintptr_t DirectionalTimer::jmp_ret{ NULL };
uintptr_t DirectionalTimer::jmp_ja{ NULL };
bool DirectionalTimer::cheaton{ NULL };


// clang-format off
// only in clang/icl mode on x64, sorry
#if 1
static naked void detour() { // vergil gains from this too, but it was breaking summoned swords and i don't care enough to figure out how to split em
    __asm {
        cmp byte ptr [DirectionalTimer::cheaton], 0
        je originalcode

        cmp [PlayerTracker::playerid], 1 // dante
        je dantecode
        jmp originalcode

        dantecode:
        cmp dword ptr [rdi+0x30], 0x2000 // leave backforwards as default
        jne retcode
        originalcode:
        comiss xmm2,xmm6
        ja jacode
        retcode:
        jmp qword ptr [DirectionalTimer::jmp_ret]

        jacode:
        jmp qword ptr [DirectionalTimer::jmp_ja]
    }
}

#endif
// clang-format on

void DirectionalTimer::init_check_box_info() {
    m_check_box_name = m_prefix_check_box_name + std::string(get_name());
    m_hot_key_name = m_prefix_hot_key_name + std::string(get_name());
}

std::optional<std::string> DirectionalTimer::on_initialize() {
    init_check_box_info();

    m_is_enabled = &DirectionalTimer::cheaton;
    m_on_page = Page_DanteCheat;
    m_depends_on = { "PlayerTracker" };
    m_full_name_string = "Remove Directional Input Timer";
    m_author_string = "SSSiyan";
    m_description_string = "In the vanilla game, there is a timer that keeps some directional inputs (such as Dante's Trick) valid after you let go of the stick. This removes that timer.";

    set_up_hotkey();

    auto base = g_framework->get_module().as<HMODULE>(); // note HMODULE
    auto addr = m_patterns_cache->find_addr(base, "0F 2F D6 0F 87 ? ? ? ? 48 8B D7 48 8B CB E8 ? ? ? ? 48 8B 43 50"); // timer
    if (!addr) {
        return "Unable to find DirectionalTimer pattern 1.";
    }

#if 1
    if (!install_new_detour(addr.value(), m_detour, &detour, &jmp_ret, 9)) {
        //  return a error string in case something goes wrong
        spdlog::error("[{}] failed to initialize", get_name());
        return "Failed to initialize DirectionalTimer";
    }
    DirectionalTimer::jmp_ja = addr.value() + 0x97;
#endif
    //m_patch01 = Patch::create(addr.value()+2, { 0x13 }, false);
    //m_patch02 = Patch::create(addr2.value()+2, { 0x18 }, false);

    return Mod::on_initialize();
}

/*void DirectionalTimer::on_config_load(const utility::Config& cfg) {
    m_patch01->toggle(&DirectionalTimer::cheaton);
    m_patch02->toggle(&DirectionalTimer::cheaton);
}*/
