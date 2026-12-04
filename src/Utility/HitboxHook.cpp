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

    void update(float dt) {
        PlayLayer::update(dt);

        // Lazy-create on first update so m_objectLayer is guaranteed to exist.
        if (!m_fields->node) {
            m_fields->node = Radium::HitboxNode::create();
            if (m_fields->node) {
                m_fields->node->setZOrder(100);
                m_fields->node->setPosition({0, 0});
                // KEY FIX: parent to m_objectLayer (world space), not PlayLayer.
                if (m_objectLayer) {
                    m_objectLayer->addChild(m_fields->node);
                } else {
                    this->addChild(m_fields->node);
                }
            }
        }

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

    void onQuit() {
        if (m_fields->node) {
            m_fields->node->removeFromParentAndCleanup(true);
            m_fields->node = nullptr;
        }
        PlayLayer::onQuit();
    }
};
