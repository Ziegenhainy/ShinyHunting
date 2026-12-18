#include "../classes/shinySaveManager.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;


#include <Geode/modify/LevelSearchLayer.hpp>
class $modify(HookedLevelSearchLayer, LevelSearchLayer) {
	bool init(int type) {
		if (!LevelSearchLayer::init(type)) return false;
		
		auto spr = CircleButtonSprite::createWithSpriteFrameName(
			"shiny_search_icon.png"_spr,
			1.0f,
			CircleBaseColor::Green,
			CircleBaseSize::Small);
		
		auto shinySearchBtn = CCMenuItemExt::createSpriteExtra(
			spr, 
			[this](CCMenuItemSpriteExtra*){
				shinySearch();
			}
		);
		
		auto otherFilterMenu = getChildByID("other-filter-menu");
		
		otherFilterMenu->addChild(shinySearchBtn);

		otherFilterMenu->updateLayout();

		return true;
	}

	void shinySearch() {
		std::string searchQuery;
		
		std::vector<std::pair<int, std::string>> shiniesList;
		
		for (auto & [id, shinyData] : ShinySaveManager::get()->shinyCompletions) {
			if (shinyData.difficulty) continue; // difficulty is only used for main levels
			shiniesList.push_back(std::pair<int, std::string>(shinyData.likes, id));
			log::debug("{}", shinyData.likes);
		}
		std::sort(shiniesList.begin(), shiniesList.end(), [](auto &left, auto &right) {
			return left.first > right.first;
		});

		for (auto pair : shiniesList) {
			searchQuery += pair.second + ",";
		}
		
		if (!searchQuery.empty()) {
			searchQuery.pop_back();
		}
		searchQuery += "&gameVersion=22";

		auto gjSearchObj = GJSearchObject::create(SearchType::Type19, searchQuery);
		auto listLayer = LevelBrowserLayer::create(gjSearchObj);
		auto listLayerScene = CCScene::create();
		listLayerScene->addChild(listLayer);
		auto transition = CCTransitionFade::create(0.5, listLayerScene);
		CCDirector::sharedDirector()->pushScene(transition);
	}
};