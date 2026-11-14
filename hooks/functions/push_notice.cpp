#include "../../features/visuals/visuals.hpp"
#include "../../features/aimbot/aimbot.hpp"
#include "../../features/misc/misc.hpp"
#include "../../menu/config/config.hpp"
#include "../../sdk/sdk.hpp"
#include "../hooks.hpp"

#include <format>
#include <sstream>
#include <string>

std::string rgb_to_hex(int r, int g, int b, bool with_hash) {
    std::stringstream ss;

    if (with_hash)
        ss << "#";

    ss << std::hex << (r << 16 | g << 8 | b);
    return ss.str();
}

void __fastcall sdk::hooks::push_notice::push_notice(
    int ecx,
    int edx,
    const char* text,
    int str_len,
    const char* null
) {
    auto print_text = [](int m_ecx, int m_edx, std::string str) {
        auto accent = rgb_to_hex(
            static_cast<int>(menu::menu_accent[0] * 255),
            static_cast<int>(menu::menu_accent[1] * 255),
            static_cast<int>(menu::menu_accent[2] * 255),
            true
        );

        auto gray = rgb_to_hex(190, 190, 190, true);

        std::string this_str = std::vformat(
            xs("<font color=\"{}\">dna</font><font color=\"#7d7d7d\"> | </font><font color=\"{}\">{}</font>"),
            std::make_format_args(accent, gray, str)
        );

        return ofunc(
            m_ecx,
            m_edx,
            this_str.data(),
            static_cast<int>(this_str.size()),
            this_str.data()
        );
        };

    auto spotify_text = [](int m_ecx, int m_edx, std::string str) {
        auto accent = rgb_to_hex(
            static_cast<int>(menu::menu_accent[0] * 255),
            static_cast<int>(menu::menu_accent[1] * 255),
            static_cast<int>(menu::menu_accent[2] * 255),
            true
        );

        auto gray = rgb_to_hex(190, 190, 190, true);

        std::string this_str = std::vformat(
            xs("<font color=\"{}\">spotify</font><font color=\"#7d7d7d\"> | </font><font color=\"{}\">{}</font>"),
            std::make_format_args(accent, gray, str)
        );

        return ofunc(
            m_ecx,
            m_edx,
            this_str.data(),
            static_cast<int>(this_str.size()),
            this_str.data()
        );
        };

    switch (FNV1A::Hash(text)) {
    case FNV1A::HashConst(("#dna#_print_created")):
        return print_text(ecx, edx, xs("created config"));

    case FNV1A::HashConst(("#dna#_print_saved")):
        return print_text(ecx, edx, xs("saved config"));

    case FNV1A::HashConst(("#dna#_print_loaded")):
        return print_text(ecx, edx, xs("loaded config"));

    case FNV1A::HashConst(("#dna#_print_marker_saved")):
        return print_text(ecx, edx, xs("markers saved"));

    case FNV1A::HashConst(("#dna#_print_marker_loaded")):
        return print_text(ecx, edx, xs("markers loaded"));

    case FNV1A::HashConst(("#dna#_print_refreshed")):
        return print_text(ecx, edx, xs("refreshed config"));

    case FNV1A::HashConst(("#dna#_print_reloaded")):
        return print_text(ecx, edx, xs("reloaded fonts"));

    case FNV1A::HashConst(("#dna#_print_updated_hud")):
        return print_text(ecx, edx, xs("force updated"));

    case FNV1A::HashConst(("#dna#_print_saved_c")):
        return print_text(ecx, edx, xs("saved checkpoint"));

    case FNV1A::HashConst(("#dna#_print_save_c")):
        return print_text(ecx, edx, xs("failed to save position"));

    case FNV1A::HashConst(("#dna#_print_tp_c")):
        return print_text(ecx, edx, xs("teleported to saved checkpoint"));

    case FNV1A::HashConst(("#dna#_print_next_c")):
        return print_text(ecx, edx, xs("next position"));

    case FNV1A::HashConst(("#dna#_print_prev_c")):
        return print_text(ecx, edx, xs("previous position"));

    case FNV1A::HashConst(("#dna#_print_undid_c")):
        return print_text(ecx, edx, xs("undid position"));

    case FNV1A::HashConst(("#dna#_print_jumpbugged")):
        return print_text(ecx, edx, xs("jumpbug"));

    case FNV1A::HashConst(("#dna#_print_edgebugged")):
        return print_text(ecx, edx, xs("edgebug"));

    case FNV1A::HashConst(("#dna#_print_pixelsurfed")):
        return print_text(ecx, edx, xs("pixelsurf"));

    case FNV1A::HashConst(("#dna#_print_unloaded")):
        return print_text(ecx, edx, xs("unloaded"));

    case FNV1A::HashConst(("#dna#_print_hit_1")):
        return print_text(
            ecx,
            edx,
            std::vformat(
                xs("hit {} for {} damage ({} remaining)"),
                std::make_format_args(
                    features::misc::hitinfo.player_name,
                    features::misc::hitinfo.damage,
                    features::misc::hitinfo.health
                )
            )
        );

    case FNV1A::HashConst(("#dna#_print_hit_2")):
        return print_text(
            ecx,
            edx,
            std::vformat(
                xs("hit {} in the {} for {} damage ({} remaining)"),
                std::make_format_args(
                    features::misc::hitinfo.player_name,
                    features::misc::hitinfo.hitgroup,
                    features::misc::hitinfo.damage,
                    features::misc::hitinfo.health
                )
            )
        );

    case FNV1A::HashConst(("#dna#_spotify_paused")):
        return spotify_text(ecx, edx, xs("now paused"));

    case FNV1A::HashConst(("#dna#_spotify_advertisement")):
        return spotify_text(ecx, edx, xs("advertisement is now playing"));

    case FNV1A::HashConst(("#dna#_spotify_switch")):
        return spotify_text(
            ecx,
            edx,
            std::vformat(
                xs("now playing: {}"),
                std::make_format_args(
                    features::visuals::current_spotify_song
                )
            )
        );
    }

    ofunc(ecx, edx, text, str_len, null);
}