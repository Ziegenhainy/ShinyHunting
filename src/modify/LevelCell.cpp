#include "../classes/shinySaveManager.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

const char* levelSearchNormals[] = {
	"difficulty_00_btn_001.png",
	"difficulty_01_btn_001.png",
	"difficulty_02_btn_001.png",
	"difficulty_03_btn_001.png",
	"difficulty_04_btn_001.png",
	"difficulty_05_btn_001.png",
	"difficulty_06_btn_001.png",
	"difficulty_07_btn_001.png",
	"difficulty_08_btn_001.png",
	"difficulty_09_btn_001.png",
	"difficulty_10_btn_001.png",
	"difficulty_auto_btn_001.png",
};
const char* levelSearchShinies[] = {
	"shiny_NA.png"_spr,
	"shiny_easy.png"_spr,
	"shiny_normal.png"_spr,
	"shiny_hard.png"_spr,
	"shiny_harder.png"_spr,
	"shiny_insane.png"_spr,
	"shiny_hard_demon_short.png"_spr,
	"shiny_easy_demon_short.png"_spr,
	"shiny_medium_demon_short.png"_spr,
	"shiny_insane_demon_short.png"_spr,
	"shiny_extreme_demon_short.png"_spr,
	"shiny_auto.png"_spr,
};

#include <Geode/modify/LevelCell.hpp>
class $modify(HookedLevelCell, LevelCell) {
	void loadFromLevel(GJGameLevel* level) {
		LevelCell::loadFromLevel(level);
		if (ShinySaveManager::get()->shinyCompletions.contains(fmt::to_string(level->m_levelID.value()))) {
			// updateShinyCompletions(level);
			auto difficultyContainer = m_mainLayer->getChildByID("difficulty-container");
			if (difficultyContainer == nullptr) return;
			auto difficultySprite = static_cast<CCSprite*>(difficultyContainer->getChildByID("difficulty-sprite"));
			if (difficultySprite == nullptr) return;
			
			for (int i = 0; i < 12; i++) {
				if (isSpriteFrameName(difficultySprite, levelSearchNormals[i])) {
					difficultySprite->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName(levelSearchShinies[i]));
					break;
				}
			}
		}
	}
};