#include <Geode/Geode.hpp>
#include <Geode/modify/CCTouchDispatcher.hpp>

#include <imgui-cocos.hpp>
#include <imgui.h>

#include "Utility/Ui.hpp"

using namespace geode::prelude;

#ifdef GEODE_IS_MOBILE

class $modify(RadiumTouchDispatcher, CCTouchDispatcher) {
    void touches(CCSet* touches, CCEvent* event, unsigned int type) {
        if (!touches) {
            return CCTouchDispatcher::touches(touches, event, type);
        }

        auto* touch = static_cast<CCTouch*>(touches->anyObject());
        if (!touch) {
            return CCTouchDispatcher::touches(touches, event, type);
        }

        // Always mirror touch state into ImGui so its internal mouse state
        // (including in-progress drags) stays consistent. This is what keeps
        // WantCaptureMouse accurate from frame to frame.
        if (Radium::Ui::isReady()) {
            ImGuiIO& io = ImGui::GetIO();
            ImVec2 pos = ImGuiCocos::cocosToFrame(touch->getLocation());

            io.AddMouseSourceEvent(ImGuiMouseSource_TouchScreen);
            io.AddMousePosEvent(pos.x, pos.y);

            if (type == CCTOUCHBEGAN) {
                io.AddMouseButtonEvent(0, true);
            } else if (type == CCTOUCHENDED || type == CCTOUCHCANCELLED) {
                io.AddMouseButtonEvent(0, false);
            }

            // KEY FIX: only consume the touch when ImGui actually wants it
            // (cursor/touch is over an ImGui window, or an ImGui drag is in
            // progress). Previously this consumed every touch whenever the
            // UI was open, which starved GD's CCLayer buttons.
            if (io.WantCaptureMouse) {
                return;
            }
        }

        // ImGui does not want this touch — let Geometry Dash handle it.
        CCTouchDispatcher::touches(touches, event, type);
    }
};

#endif
