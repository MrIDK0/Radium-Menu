#pragma once

#include <Geode/Geode.hpp>
#include <deque>
#include <vector>

namespace Radium {

    class HitboxNode : public cocos2d::CCDrawNode {
    public:
        static HitboxNode* create();
        bool init();

        void drawCircleHitbox(cocos2d::CCPoint const& center, float radius, cocos2d::ccColor4B col);
        void drawPolygonHitbox(std::vector<cocos2d::CCPoint> const& points, cocos2d::ccColor4B col);
        void drawRectangleHitbox(cocos2d::CCRect const& rect, cocos2d::ccColor4B col);
        void drawPathLine(cocos2d::CCPoint const& point, cocos2d::_ccColor4F const& color);

        void clearQueue();
        void addToPlayer1Queue(cocos2d::CCRect const& rect);
        void addToPlayer2Queue(cocos2d::CCRect const& rect);

        void drawForPlayer1(PlayerObject* obj);
        void drawForPlayer2(PlayerObject* obj);
        void drawForObject(GameObject* obj);

        std::vector<cocos2d::CCPoint> triangleForObject(GameObject* obj);
        std::vector<cocos2d::CCPoint> quadrilateralForObject(GameObject* obj);

        // Options (synced from Radium::Hitboxes each frame)
        float m_thickness     = 0.5f;
        float m_trailLength   = 400.f;
        bool  m_drawTrail     = false;
        bool  m_noLimitTrail  = false;

    private:
        std::deque<cocos2d::CCRect> m_player1Queue;
        std::deque<cocos2d::CCRect> m_player2Queue;
    };

}
