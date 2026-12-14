#include "../classes/shinySaveManager.hpp"
#include "Geode/cocos/particle_nodes/CCParticleSystemQuad.h"
#include <Geode/Geode.hpp>

using namespace geode::prelude;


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
		CCParticleSystemQuad* m_particles;
		float m_ogPercentSize = 0.0;
	};

	void shinyCheck(GJGameLevel* level) {
		log::debug({"stars: {}"}, level->m_stars);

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

		if (!m_fields->m_particles) {
			auto shinyParticles = GameToolbox::particleFromString("1000a-1a3a2a5a-180a180a0a0a10a10a0a0a20a0a0a0a0a0a21a0a0.733333a0a0.937255a0a0.988235a0a1a0a8a4a0a0a1a0a0.882353a0a0a0a0a0a0a0a0a0a4a4a20a0a0a0a1a2a1a0a0a0a4a0a0a0a0a0a0a0a0a0a0a0a0a0a0", CCParticleSystemQuad::create(), false);
			m_difficultySprite->addChild(shinyParticles);
			
			m_fields->m_particles = shinyParticles;
		}
		m_fields->m_particles->setPosition(m_difficultySprite->getContentWidth()/2, level->m_stars == 10 ? 36.f : 27);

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