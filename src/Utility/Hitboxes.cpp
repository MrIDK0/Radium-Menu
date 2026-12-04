#include "Hitboxes.hpp"

#include <Geode/Geode.hpp>
#include <imgui.h>

using namespace geode::prelude;

namespace Radium::Hitboxes {

    static bool s_enabled       = false;
    static bool s_drawTrail     = false;
    static bool s_noLimitTrail  = false;

    bool isEnabled() { return s_enabled; }
    bool drawTrail() { return s_drawTrail; }
    bool noLimitTrail() { return s_noLimitTrail; }

    void setEnabled(bool enabled) {
        s_enabled = enabled;
        Mod::get()->setSavedValue("radium.hitboxes.enabled", enabled);
    }

    void load() {
        auto mod = Mod::get();
        s_enabled      = mod->getSavedValue<bool>("radium.hitboxes.enabled", false);
        s_drawTrail    = mod->getSavedValue<bool>("radium.hitboxes.trail", false);
        s_noLimitTrail = mod->getSavedValue<bool>("radium.hitboxes.noLimitTrail", false);
    }

    void renderUi() {
        ImGui::TextColored(ImVec4(0.49f, 0.77f, 1.f, 1.f), "Hitboxes");
        ImGui::Separator();

        bool enabled = s_enabled;
        if (ImGui::Checkbox("Show hitboxes##radium-hitboxes", &enabled)) {
            setEnabled(enabled);
        }

        if (enabled) {
            ImGui::Indent();

            bool trail = s_drawTrail;
            if (ImGui::Checkbox("Show trail##radium-hitbox-trail", &trail)) {
                s_drawTrail = trail;
                Mod::get()->setSavedValue("radium.hitboxes.trail", trail);
            }

            if (s_drawTrail) {
                bool noLimit = s_noLimitTrail;
                if (ImGui::Checkbox("No trail limit##radium-hitbox-nolimit", &noLimit)) {
                    s_noLimitTrail = noLimit;
                    Mod::get()->setSavedValue("radium.hitboxes.noLimitTrail", noLimit);
                }
            }

            ImGui::Unindent();
        }
    }

}
