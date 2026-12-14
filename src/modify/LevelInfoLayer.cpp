#include "../classes/shinySaveManager.hpp"

const char* levelInfoNormals[] = {
	"difficulty_00_btn_001.png",
	"difficulty_01_btn_001.png",
	"difficulty_02_btn_001.png",
	"difficulty_03_btn_001.png",
	"difficulty_04_btn_001.png",
	"difficulty_05_btn_001.png",
	"difficulty_06_btn2_001.png",
	"difficulty_07_btn2_001.png",
	"difficulty_08_btn2_001.png",
	"difficulty_09_btn2_001.png",
	"difficulty_10_btn2_001.png",
	"difficulty_auto_btn_001.png",
};
const char* levelInfoShinies[] = {
	"shiny_NA.png"_spr,
	"shiny_easy.png"_spr,
	"shiny_normal.png"_spr,
	"shiny_hard.png"_spr,
	"shiny_harder.png"_spr,
	"shiny_insane.png"_spr,
	"shiny_hard_demon.png"_spr,
	"shiny_easy_demon.png"_spr,
	"shiny_medium_demon.png"_spr,
	"shiny_insane_demon.png"_spr,
	"shiny_extreme_demon.png"_spr,
	"shiny_auto.png"_spr,
};

#include <Geode/modify/LevelInfoLayer.hpp>
class $modify(HookedLevelInfoLayer, LevelInfoLayer) {
	struct Fields {
		CCMenuItemSpriteExtra* m_shinyPlayBtn;
		float m_ogPercentSize = 0.0;
	};

	void shinyCheck(GJGameLevel* level) {
		
		if (!ShinySaveManager::get()->shinyCompletions.contains(fmt::to_string(level->m_levelID.value()))) return;
		
		ShinySaveManager::get()->updateShinyCompletions(level);
		if (!m_fields->m_shinyPlayBtn) {
			auto shinyPlaySprite = CircleButtonSprite::createWithSpriteFrameName(
				"shiny_play.png"_spr,
				1.f,
				CircleBaseColor::Green,
				CircleBaseSize::Small
			);

			auto shinyPlayBtn = CCMenuItemExt::createSpriteExtra(
				shinyPlaySprite, 
				[this](CCMenuItemSpriteExtra*){
					m_level->setUserFlag("shiny-replay"_spr);
					onPlay(this);
				}
			);
			
			m_playBtnMenu->addChild(shinyPlayBtn);
			shinyPlayBtn->setPosition(m_playSprite->getPositionX() + 20, m_playSprite->getPositionY());
			m_fields->m_shinyPlayBtn = shinyPlayBtn;
		}

		for (int i = 0; i < 12; i++) {
			if (m_difficultySprite != nullptr && isSpriteFrameName(m_difficultySprite, levelInfoNormals[i])) {
				m_difficultySprite->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName(levelInfoShinies[i]));
				break;
			}
		}
		auto normalModeBar = getChildByID("normal-mode-bar");
		if (normalModeBar != nullptr)
			static_cast<CCSprite*>(normalModeBar->getChildByIndex(0))->setColor({ 230, 194, 15 }); 
		auto normalPercentLabel = static_cast<CCLabelBMFont*>(getChildByID("normal-mode-percentage"));
		if (normalPercentLabel == nullptr) return;
		normalPercentLabel->setFntFile("goldFont.fnt");
		normalPercentLabel->setScale(m_fields->m_ogPercentSize ? m_fields->m_ogPercentSize * 1.25 : (m_fields->m_ogPercentSize = normalPercentLabel->getScale()) * 1.25);
	
	}

	bool init(GJGameLevel* level, bool challenge) {
		if (!LevelInfoLayer::init(level, challenge)) return false;

		if (level != nullptr) shinyCheck(level);
		
		return true;
	}

	void updateLabelValues() {
		LevelInfoLayer::updateLabelValues();

		if (m_level != nullptr) shinyCheck(m_level);
	}
};