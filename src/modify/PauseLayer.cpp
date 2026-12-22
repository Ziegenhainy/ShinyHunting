#include "PlayLayer.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

#include <Geode/modify/PauseLayer.hpp>
#include <string>
class $modify(HookedPauseLayer, PauseLayer) {
    struct Fields {
        CCMenuItemSpriteExtra* m_leaveAutohuntBtn;
    };

    void onLeaveAutoHuntBtnPressed() {
        m_fields->m_leaveAutohuntBtn->setVisible(false);
    }

	void customSetup() {
		PauseLayer::customSetup();
		auto playLayer = static_cast<HookedPlayLayer*>(PlayLayer::get());
		playLayer->checkLegalAttempt();

        if (playLayer->m_fields->m_autohunt) {
            auto autoHuntSprite = CircleButtonSprite::createWithSpriteFrameName(
				"shiny_autohunt_leave.png"_spr,
				1.f,
				CircleBaseColor::Green,
				CircleBaseSize::Tiny
			);

			CCMenuItemSpriteExtra* leaveAutoHuntBtn = CCMenuItemExt::createSpriteExtra(
				autoHuntSprite, 
				[this, playLayer, leaveAutoHuntBtn](CCMenuItemSpriteExtra*){
					playLayer->m_fields->m_autohunt = false;
                    onLeaveAutoHuntBtnPressed();
				}
			);
            m_fields->m_leaveAutohuntBtn = leaveAutoHuntBtn;
            auto menu = m_mainLayer->getChildByID("right-button-menu");
            menu->addChild(leaveAutoHuntBtn);
            menu->updateLayout();
        }

		if (!Mod::get()->getSettingValue<bool>("show-odds")) return;

        auto oddsPosition = Mod::get()->getSettingValue<std::string>("odds-position");

		Label* shinyOdds = Label::create(playLayer->m_fields->m_legalAttempt 
			? fmt::format("{} in {:.0f} Shiny Odds", playLayer->m_fields->m_bonusMult, ceil(8192 / playLayer->m_fields->m_odds))
			: playLayer->m_fields->m_shinyReplay
			? "1 in 1 Shiny Odds lol"
            : playLayer->m_fields->m_sessionBan
            ? "Shiny Disabled"
            : "Shinies Disabled",
			"chatFont.fnt");
        if (playLayer->m_fields->m_odds == HookedPlayLayer::MAX_ODDS) {
            shinyOdds->setColor({ 255, 255, 0 });
        }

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