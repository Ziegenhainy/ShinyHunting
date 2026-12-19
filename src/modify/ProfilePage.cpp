#include "../classes/shinySaveManager.hpp"
#include "../classes/shinyLevelBreakdown.hpp"

#include <Geode/Enums.hpp>
#include <Geode/modify/ProfilePage.hpp>
#include <Geode/Geode.hpp>

using namespace geode::prelude;


class $modify(HookedProfilePage, ProfilePage) {
	struct Fields {
		bool m_shinyStatsAdded = false;
	};

	void onShinyBreakdownBtnPressed() {
		int shinyCounts[11] = {0};
		int mainLevels = 0;
		bool challenge = false;
		for (auto &[id, shinyData] : ShinySaveManager::get()->shinyCompletions) {
			if (shinyData.difficulty) {
				if (id == "3001") challenge = true;
				mainLevels++;
				if (shinyData.difficulty == (int) GJDifficulty::Demon) shinyCounts[8]++;
				else shinyCounts[shinyData.difficulty-1]++;
			} else if (shinyData.stars) {
				if (shinyData.stars == 1) shinyCounts[5]++;
				else if (shinyData.stars == 2) shinyCounts[0]++;
				else if (shinyData.stars == 3) shinyCounts[1]++;
				else if (shinyData.stars <= 5) shinyCounts[2]++;
				else if (shinyData.stars <= 7) shinyCounts[3]++;
				else if (shinyData.stars <= 9) shinyCounts[4]++;
				else if (shinyData.demon_diff == 0) shinyCounts[8]++;
				else if (shinyData.demon_diff <= 4) shinyCounts[shinyData.demon_diff+3]++;
				else shinyCounts[shinyData.demon_diff+4]++;
			}
		}
		ShinyLevelBreakdown::create(shinyCounts, mainLevels, challenge)->show();
	}

	int getRatedShinyCount() {
		int count = 0;

		for (auto &[id, shinyData] : ShinySaveManager::get()->shinyCompletions) {
			if (shinyData.stars) count++;
		}

		return count;
	}

	void loadPageFromUserInfo(GJUserScore* score) {
		ProfilePage::loadPageFromUserInfo(score);

		if (!m_ownProfile || m_fields->m_shinyStatsAdded || Mod::get()->getSettingValue<bool>("disable-shiny-count")) return;

		auto statsMenu = m_mainLayer->getChildByID("stats-menu");
		
		auto ShinyCountContainer = CCNode::create();

		auto shinyCount = Label::create(fmt::to_string(getRatedShinyCount()), "bigFont.fnt");
		auto shinyIcon = CCSprite::createWithSpriteFrameName("shiny_count_icon.png"_spr);
		
		

		auto shinyBreakdownBtn = CCMenuItemExt::createSpriteExtra(
			shinyIcon, 
			[this](CCMenuItemSpriteExtra*){
				onShinyBreakdownBtnPressed();
			}
		);
		
		ShinyCountContainer->setLayoutOptions(AxisLayoutOptions::create());

		ShinyCountContainer->addChild(shinyCount);
		shinyCount->setScale(0.6);

		ShinyCountContainer->setID("shiny-count-container"_spr);
		shinyBreakdownBtn->setID("shiny-icon"_spr);

		ShinyCountContainer->setScaledContentSize(shinyCount->getScaledContentSize());
		shinyCount->setAnchorPoint({0.f, 0.f});
		
		
		statsMenu->addChild(ShinyCountContainer, 1);
		statsMenu->addChild(shinyBreakdownBtn, 1);

		statsMenu->updateLayout();

		m_fields->m_shinyStatsAdded = true;
	}
};