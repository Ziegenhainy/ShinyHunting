#include "PlayLayer.hpp"

#include <Geode/modify/PauseLayer.hpp>
class $modify(HookedPauseLayer, PauseLayer) {
	void customSetup() {
		PauseLayer::customSetup();
		auto playLayer = static_cast<HookedPlayLayer*>(PlayLayer::get());
		playLayer->checkLegalAttempt();

		if (!Mod::get()->getSettingValue<bool>("show-odds")) return;

		Label* shinyOdds = Label::create(playLayer->m_fields->m_legalAttempt 
			? fmt::format("1 in {:.0f} Shiny Odds", 8192 / playLayer->m_fields->m_odds)
			: playLayer->m_fields->m_shinyReplay
			? "1 in 1 Shiny Odds lol"
			: "Shinies Disabled",
			"chatFont.fnt");
		
		shinyOdds->setAnchorPoint({0.f, 0.f});
		shinyOdds->setPosition(20, 0);
		shinyOdds->setScale(0.75);
		shinyOdds->setOpacity(64);
		m_mainLayer->getChildByID("background")->addChild(shinyOdds);
	}
};