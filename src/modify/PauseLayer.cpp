#include "PlayLayer.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

#include <Geode/modify/PauseLayer.hpp>
#include <string>
class $modify(HookedPauseLayer, PauseLayer) {
	void customSetup() {
		PauseLayer::customSetup();
		auto playLayer = static_cast<HookedPlayLayer*>(PlayLayer::get());
		playLayer->checkLegalAttempt();

		if (!Mod::get()->getSettingValue<bool>("show-odds")) return;

        auto oddsPosition = Mod::get()->getSettingValue<std::string>("odds-position");

		Label* shinyOdds = Label::create(playLayer->m_fields->m_legalAttempt 
			? fmt::format("1 in {:.0f} Shiny Odds", 8192 / playLayer->m_fields->m_odds)
			: playLayer->m_fields->m_shinyReplay
			? "1 in 1 Shiny Odds lol"
            : playLayer->m_fields->m_sessionBan
            ? "Shiny Disabled"
            : "Shinies Disabled",
			"chatFont.fnt");
        
        auto background = m_mainLayer->getChildByID("background");
        shinyOdds->setPosition(20, 0);
        auto anchorX = 0.f;
        auto anchorY = 0.f;
        if (oddsPosition == "bottom-right" || oddsPosition == "top-right") {
            shinyOdds->setPositionX(background->getContentWidth()-20);
            anchorX = 1.f;
        }
        
        if (oddsPosition == "top-left" || oddsPosition == "top-right") {
            shinyOdds->setPositionY(background->getContentHeight());
            anchorY = 1.f;
        }

        shinyOdds->setAnchorPoint({anchorX, anchorY});
        
        shinyOdds->setScale(0.75);
		shinyOdds->setOpacity(64);
		background->addChild(shinyOdds);
	}
};