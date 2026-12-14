#include "../classes/shinySaveManager.hpp"

#include <Geode/modify/ProfilePage.hpp>
class $modify(HookedProfilePage, ProfilePage) {
	struct Fields {
		bool m_shinyStatsAdded = false;
	};

	void loadPageFromUserInfo(GJUserScore* score) {
		ProfilePage::loadPageFromUserInfo(score);

		if (!m_ownProfile || m_fields->m_shinyStatsAdded) return;

		auto statsMenu = m_mainLayer->getChildByID("stats-menu");
		
		auto ShinyCountContainer = CCNode::create();

		auto shinyCount = Label::create(fmt::to_string(ShinySaveManager::get()->shinyCompletions.size()), "bigFont.fnt");
		auto shinyIcon = CCSprite::createWithSpriteFrameName("shiny_count_icon.png"_spr);
		
		
		ShinyCountContainer->setLayoutOptions(AxisLayoutOptions::create());

		ShinyCountContainer->addChild(shinyCount);
		shinyCount->setScale(0.6);

		ShinyCountContainer->setID("shiny-count-container"_spr);
		shinyIcon->setID("shiny-icon"_spr);

		ShinyCountContainer->setScaledContentSize(shinyCount->getScaledContentSize());
		shinyCount->setAnchorPoint({0.f, 0.f});
		
		
		statsMenu->addChild(ShinyCountContainer, 1);
		statsMenu->addChild(shinyIcon, 1);

		statsMenu->updateLayout();

		m_fields->m_shinyStatsAdded = true;
	}
};