#include "../classes/shinySaveManager.hpp"
#include "Geode/cocos/particle_nodes/CCParticleSystemQuad.h"
#include <Geode/Geode.hpp>

using namespace geode::prelude;


const char* mainLevelNormals[] = {
	"diffIcon_00_btn_001.png",
	"diffIcon_01_btn_001.png",
	"diffIcon_02_btn_001.png",
	"diffIcon_03_btn_001.png",
	"diffIcon_04_btn_001.png",
	"diffIcon_05_btn_001.png",
	"diffIcon_06_btn_001.png",
	"diffIcon_07_btn_001.png",
	"diffIcon_08_btn_001.png",
	"diffIcon_09_btn_001.png",
	"diffIcon_10_btn_001.png",
	"diffIcon_auto_btn_001.png",

};
const char* mainLevelShinies[] = {
	"shiny_NA_icon.png"_spr,
	"shiny_easy_icon.png"_spr,
	"shiny_normal_icon.png"_spr,
	"shiny_hard_icon.png"_spr,
	"shiny_harder_icon.png"_spr,
	"shiny_insane_icon.png"_spr,
	"shiny_hard_demon_icon.png"_spr,
	"shiny_easy_demon_icon.png"_spr,
	"shiny_medium_demon_icon.png"_spr,
	"shiny_insane_demon_icon.png"_spr,
	"shiny_extreme_demon_icon.png"_spr,
	"shiny_auto_icon.png"_spr,
};

#include <Geode/modify/LevelPage.hpp>
class $modify(HookedLevelPage, LevelPage) {
	struct Fields {
		float m_ogPercentSize = 0.0;
		CCMenuItemSpriteExtra* m_shinyPlayBtn;
		CCNode* m_particles;
	};

	bool init(GJGameLevel* level) {
		if (!LevelPage::init(level)) return false;
		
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
		
		auto shinyParticleContainer = CCNode::create();
		auto shinyParticles = GameToolbox::particleFromString("1000a-1a3a2a5a-180a180a0a0a10a10a0a0a20a0a0a0a0a0a21a0a0.733333a0a0.937255a0a0.988235a0a1a0a8a4a0a0a1a0a0.882353a0a0a0a0a0a0a0a0a0a4a4a20a0a0a0a1a2a1a0a0a0a4a0a0a0a0a0a0a0a0a0a0a0a0a0a0", CCParticleSystemQuad::create(), false);
		m_difficultySprite->addChild(shinyParticleContainer);
		shinyParticleContainer->addChild(shinyParticles);

		m_fields->m_particles = shinyParticleContainer;
		shinyParticleContainer->setVisible(false);
		shinyParticleContainer->setPosition(m_difficultySprite->getContentSize()/2);

		m_levelMenu->addChild(shinyPlayBtn);
		shinyPlayBtn->setPosition(190, 0);
		
		m_fields->m_shinyPlayBtn = shinyPlayBtn;
		m_fields->m_shinyPlayBtn->setVisible(false);
		return true;
	}

	void updateDynamicPage(GJGameLevel* level) {
		LevelPage::updateDynamicPage(level);
		log::info("{}", level->m_levelID);
		if (level == nullptr) return;
		if (ShinySaveManager::get()->shinyCompletions.contains(fmt::to_string(level->m_levelID.value()))) {
			m_fields->m_particles->setVisible(true);
			m_fields->m_shinyPlayBtn->setVisible(true);
			m_normalProgressBar->setColor({ 230, 194, 15 }); 
			m_normalProgressLabel->setFntFile("goldFont.fnt");
			m_normalProgressLabel->setScale(m_fields->m_ogPercentSize ? m_fields->m_ogPercentSize * 1.25 : (m_fields->m_ogPercentSize = m_normalProgressLabel->getScale()) * 1.25);
			for (int i = 0; i < 12; i++) {
				if (isSpriteFrameName(m_difficultySprite, mainLevelNormals[i])) {
					m_difficultySprite->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName(mainLevelShinies[i]));
					break;
				}
			}
		}
		else if (m_fields->m_ogPercentSize) {
			m_fields->m_particles->setVisible(false);
			m_fields->m_shinyPlayBtn->setVisible(false);
			m_normalProgressBar->setColor({ 0, 255, 0 }); 
			m_normalProgressLabel->setFntFile("bigFont.fnt");
			m_normalProgressLabel->setScale(m_fields->m_ogPercentSize);
		}
	}
};