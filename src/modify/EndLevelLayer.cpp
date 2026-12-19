#include "PlayLayer.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

#include <Geode/modify/EndLevelLayer.hpp>
class $modify(HookedEndLevelLayer, EndLevelLayer) {
    void makeShinyBorder() {
        auto background = static_cast<CCSprite*>(m_mainLayer->getChildByID("background"));
        static_cast<CCSprite*>(background->getChildByID("left-border"))->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_table_side_001.png"_spr));
        static_cast<CCSprite*>(background->getChildByID("right-border"))->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_table_side_001.png"_spr));
        static_cast<CCSprite*>(background->getChildByID("top-border"))->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_table_top_001.png"_spr));
        static_cast<CCSprite*>(background->getChildByID("bottom-border"))->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_table_bottom_001.png"_spr));
    }

	void customSetup() {
		EndLevelLayer::customSetup();
		
		auto playLayer = modify_cast<HookedPlayLayer*>(m_playLayer);
        if (playLayer->m_fields->m_shinyReplay) {
            makeShinyBorder();
            return;
        }

		if (!playLayer->m_fields->m_shinyAttempt) {
			if (!playLayer->m_fields->m_legalAttempt || Mod::get()->getSettingValue<bool>("disable-autohunt")) return;

			auto autoHuntSprite = CircleButtonSprite::createWithSpriteFrameName(
				"shiny_autohunt.png"_spr,
				1.f,
				CircleBaseColor::Green,
				CircleBaseSize::Big
			);

			CCMenuItemSpriteExtra* autoHuntBtn = CCMenuItemExt::createSpriteExtra(
				autoHuntSprite, 
				[this, playLayer, autoHuntBtn](CCMenuItemSpriteExtra*){
					geode::createQuickPopup(
						"Auto Hunt",            // title
						"Auto Hunt will reset the level automatically when you beat it, until you get the shiny. Continue?",   // content
						"Cancel", "Yes",      // buttons
						[this, playLayer, autoHuntBtn](auto, bool btn2) {
							if (btn2) {
								playLayer->m_fields->m_autohunt = true;
								onReplay(autoHuntBtn);
							}
						}
					);
				}
			);
			

			auto buttonMenu = m_mainLayer->getChildByID("button-menu");
			buttonMenu->addChild(autoHuntBtn);
			autoHuntBtn->setPosition(0.f, buttonMenu->getChildByID("retry-button")->getPositionY());
			return;
		}
		
		auto shinyVer = Label::create(Mod::get()->getVersion().toNonVString(), "chatFont.fnt");
		shinyVer->setAnchorPoint({0, 0});
		shinyVer->setColor({255,255,0});
		shinyVer->setPosition(3,6);
		shinyVer->setScale(0.5);
		shinyVer->setOpacity(64);
		m_mainLayer->getChildByID("background")->addChild(shinyVer);

		static_cast<CCSprite*>(m_mainLayer->getChildByID("level-complete-text"))->initWithSpriteFrameName("shiny_collected.png"_spr);
        makeShinyBorder();
	}
};