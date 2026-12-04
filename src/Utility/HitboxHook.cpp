#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <cmath>

#include "Utility/HitboxNode.hpp"
#include "Utility/Hitboxes.hpp"

using namespace geode::prelude;

class $modify(RadiumHitboxPlayLayer, PlayLayer) {
    struct Fields {
        Radium::HitboxNode* node = nullptr;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        m_fields->node = Radium::HitboxNode::create();
        if (m_fields->node) {
            m_fields->node->setZOrder(100);
            m_fields->node->setVisible(Radium::Hitboxes::isEnabled());
            this->addChild(m_fields->node);
        }

        return true;
    }

    void update(float dt) {
        PlayLayer::update(dt);

        auto node = m_fields->node;
        if (!node) return;

        bool enabled = Radium::Hitboxes::isEnabled();
        node->setVisible(enabled);
        if (!enabled) return;

        node->m_drawTrail    = Radium::Hitboxes::drawTrail();
        node->m_noLimitTrail = Radium::Hitboxes::noLimitTrail();

        node->clear();

        if (m_objects) {
            float px = m_player1 ? m_player1->getPositionX() : 0.f;
            for (auto obj : CCArrayExt<GameObject*>(m_objects)) {
                if (!obj) continue;
                if (std::abs(obj->getPositionX() - px) > 1200.f) continue;
                node->drawForObject(obj);
            }
        }

        if (m_player1) {
            node->addToPlayer1Queue(m_player1->getObjectRect());
            node->drawForPlayer1(m_player1);
        }
        if (m_player2) {
            node->addToPlayer2Queue(m_player2->getObjectRect());
            node->drawForPlayer2(m_player2);
        }
    }
};
