#include "PlayLayer.hpp"

using namespace geode::prelude;

#include <Geode/modify/PlayerObject.hpp>
class $modify(HookedPlayerObject, PlayerObject) {
    // bool pushButton(PlayerButton button) {
    //     if (!PlayerObject::pushButton(button)) return false;
        
    //     auto playLayer = modify_cast<HookedPlayLayer*>(PlayLayer::get());
    //     if (!playLayer) return true;

    //     if (button == PlayerButton::Jump) {
    //         playLayer->registerPress();
    //     } 

    //     return true;
    // }

    // bool releaseButton(PlayerButton button) {
    //     if (!PlayerObject::releaseButton(button)) return false;
        
    //     auto playLayer = modify_cast<HookedPlayLayer*>(PlayLayer::get());
    //     if (!playLayer) return true;
        
    //     if (button == PlayerButton::Jump) {
    //         playLayer->registerPress();
    //     }

    //     return true;
    // }
};