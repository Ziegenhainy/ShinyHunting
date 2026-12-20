#include "PlayLayer.hpp"

using namespace geode::prelude;

#include <Geode/modify/GJBaseGameLayer.hpp>
class $modify(HookedGJBaseGameLayer, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);

        auto playLayer = modify_cast<HookedPlayLayer*>(PlayLayer::get());
        if (!playLayer) return;

        playLayer->registerPress();
    }
};