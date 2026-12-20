#include <Geode/binding/PlayLayer.hpp>
#include "PlayLayer.hpp"

using namespace geode::prelude;

#include <Geode/modify/UILayer.hpp>
class $modify(HookedUILayer, UILayer) {
    bool ccTouchBegan(CCTouch* touch, CCEvent* event) {
        if (!UILayer::ccTouchBegan(touch, event)) return false;
        auto playLayer = modify_cast<HookedPlayLayer*>(PlayLayer::get());
        log::debug("Touch Down");
        if (playLayer) {
            playLayer->m_fields->m_realInputLastFrame = 2;
        }

        return true;
    }

    void ccTouchEnded(CCTouch* touch, CCEvent* event) {
        UILayer::ccTouchEnded(touch, event);
        log::debug("Touch Up");
        auto playLayer = modify_cast<HookedPlayLayer*>(PlayLayer::get());

        if (playLayer) {
            playLayer->m_fields->m_realInputLastFrame = 2;
        }
    }
};