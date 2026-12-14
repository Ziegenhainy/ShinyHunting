#include "Geode/cocos/CCDirector.h"
#include "Geode/cocos/base_nodes/CCNode.h"
#include "Geode/cocos/cocoa/CCGeometry.h"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/cocos/particle_nodes/CCParticleSystemQuad.h"
#include "Geode/cocos/platform/win32/CCGL.h"
#include "Geode/cocos/sprite_nodes/CCSpriteFrameCache.h"
#include "Geode/loader/ModEvent.hpp"
#include "Geode/loader/Priority.hpp"
#include "Geode/modify/Modify.hpp"
#include "Geode/ui/BasedButtonSprite.hpp"
#include "Geode/ui/Label.hpp"
#include "Geode/ui/Layout.hpp"
#include "Geode/utils/ColorCode.hpp"
#include "Geode/utils/SeedValue.hpp"
#include "Geode/utils/cocos.hpp"
#include "Geode/utils/random.hpp"
#include "ccTypes.h"
#include <Geode/Enums.hpp>
#include <Geode/Geode.hpp>
#include <Geode/Result.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/FMODAudioEngine.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/GameToolbox.hpp>
#include <Geode/binding/LevelBrowserLayer.hpp>
#include <algorithm>
#include <fmt/format.h>
#include <string>

using namespace geode::prelude;


struct ShinyData {
	int likes;
	int difficulty;
	bool rated;

	bool operator==(const ShinyData other) const {
		return (
			likes == other.likes &&
			difficulty == other.difficulty &&
			rated == other.rated
		);
	}
};

ShinyData shinyDataFromLvl(GJGameLevel* level) {
	ShinyData shinyData = {
		.likes = level->m_likes,
		.difficulty = (int) level->m_difficulty,
		.rated = level->m_stars.value() >= 0
	};
	
	return shinyData;
}

template<>
struct matjson::Serialize<ShinyData> {
	static Result<ShinyData> fromJson(matjson::Value const& value) {
		GEODE_UNWRAP_INTO(int likes, value["likes"].asInt());
        GEODE_UNWRAP_INTO(int difficulty, value["difficulty"].asInt());
		GEODE_UNWRAP_INTO(bool rated, value["rated"].asBool());
        return Ok(ShinyData{likes, difficulty, rated});
    }
	
    static matjson::Value toJson(ShinyData const& value) {
		auto obj = matjson::Value();
        obj["likes"] = value.likes;
        obj["difficulty"] = value.difficulty;
		obj["rated"] = value.rated;
        return obj;
    }
};

// ill refactor ts into its own class later
std::unordered_map<std::string, ShinyData> shinyCompletions;

void updateShinyCompletions(GJGameLevel* level) {
	shinyCompletions.insert_or_assign(fmt::to_string(level->m_levelID.value()), shinyDataFromLvl(level));
}

$on_mod(Loaded) {
	shinyCompletions = Mod::get()->getSavedValue<std::unordered_map<std::string, ShinyData>>("shiny-completions-V2");
	auto shinyCompletionsBackup = Mod::get()->getSavedValue<std::unordered_map<std::string, ShinyData>>("shiny-completions-V2-backup");
	if (shinyCompletionsBackup.size() > shinyCompletions.size())
	shinyCompletions = std::move(shinyCompletionsBackup);
}

$on_mod(DataSaved) {
	Mod::get()->setSavedValue("shiny-completions-V2-backup", shinyCompletions);
	Mod::get()->setSavedValue("shiny-completions-V2", shinyCompletions);
}

void migrateV1toV2Save() {
	auto shinyCompletionsOld = Mod::get()->getSavedValue<std::unordered_set<int>>("shiny-completions");

	if (shinyCompletionsOld.empty()) return;

	for (auto id : shinyCompletionsOld) {
		auto level = LevelTools::getLevel(id, true);

		log::debug("{}", level->m_likes);
		shinyCompletions.insert_or_assign(fmt::to_string(id), shinyDataFromLvl(level));
	}

	Mod::get()->getSaveContainer().erase("shiny-completions");
}

$on_mod(Loaded) {
	migrateV1toV2Save();
}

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

		auto shinyCount = Label::create(fmt::to_string(shinyCompletions.size()), "bigFont.fnt");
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

#include <Geode/modify/LevelPage.hpp>
class $modify(HookedLevelPage, LevelPage) {
	struct Fields {
		float m_ogPercentSize = 0.0;
		CCMenuItemSpriteExtra* m_shinyPlayBtn;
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
		if (shinyCompletions.contains(fmt::to_string(level->m_levelID.value()))) {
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
			m_fields->m_shinyPlayBtn->setVisible(false);
			m_normalProgressBar->setColor({ 0, 255, 0 }); 
			m_normalProgressLabel->setFntFile("bigFont.fnt");
			m_normalProgressLabel->setScale(m_fields->m_ogPercentSize);
		}
	}
};

#include <Geode/modify/LevelCell.hpp>
class $modify(HookedLevelCell, LevelCell) {
	void loadFromLevel(GJGameLevel* level) {
		LevelCell::loadFromLevel(level);

		if (shinyCompletions.contains(fmt::to_string(level->m_levelID.value()))) {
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

#include <Geode/modify/LevelInfoLayer.hpp>
class $modify(HookedLevelInfoLayer, LevelInfoLayer) {
	struct Fields {
		CCMenuItemSpriteExtra* m_shinyPlayBtn;
		float m_ogPercentSize = 0.0;
	};

	void shinyCheck(GJGameLevel* level) {
		
		if (!shinyCompletions.contains(fmt::to_string(level->m_levelID.value()))) return;
		
		updateShinyCompletions(level);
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

#include <Geode/modify/PlayLayer.hpp>
class $modify(HookedPlayLayer, PlayLayer) {
	static void onModify(auto& self) {
		self.setHookPriorityPre("PlayLayer::destroyPlayer", Priority::First);
	}

	void checkLegalAttempt() {
		m_fields->m_legalAttempt = 
			m_fields->m_legalAttempt
			&& !m_fields->m_shinyReplay
			&& !m_isPracticeMode 
			&& !m_fields->m_practiceSwitched
			&& !m_isTestMode
			&& !m_ignoreDamage
			&& !m_isPlatformer // idk how this would work yet, sort of a weird case
			&& !m_fields->m_previousStartProgress
			&& m_level->m_levelType != GJLevelType::Editor;
	}

	struct Fields {
		random::Generator m_generator = random::Generator();
		CCNode* m_shinyEffect = CCNode::create();
		Label* m_debugShinyLabel = Label::create("Hello!", "chatFont.fnt");
		Label* m_oddsLabel = Label::create("1 in 8192", "chatFont.fnt");
		float m_odds = 1.f;
		bool m_shinyAttempt = false;
		bool m_legalAttempt = false;
		bool m_practiceSwitched = false;
		bool m_shinyReplay = false;
		bool m_autohunt = false;
		bool m_levelComplete = false;
		bool m_doVeryBrieflyDelayedReset = false;
		int m_previousStartProgress = 0.0;
		int m_cooldownProgress = 2400;
	};
	
	float getHueShiftForLevel() {
		m_fields->m_generator.seed(m_level->m_levelID);
		return m_fields->m_generator.generate<float>(90, 270);
	}

	bool init(GJGameLevel* level, bool dontCreateObjects) {
		if (level->getUserFlag("shiny-replay"_spr)) {
			m_fields->m_shinyReplay = true;
			level->setUserFlag("shiny-replay"_spr, false);
		}

		if (!PlayLayer::init(level, dontCreateObjects)) return false;
		auto shinyTint = CCLayerColor::create();
		auto shinyParticles = GameToolbox::particleFromString("1000a-1a1a0.3a200a90a90a10a0a500a500a0a0a0a0a0a0a4a2a360a0a1a0a0.886275a0a0a0a1a0a1a1a0a0a0a0a0a0a0a0a1a0a0a0a0a0a0a0a0a0a0a0a0a2a1a0a0a0a4a0a0a0a0a0a0a0a0a0a0a0a0a0a0", CCParticleSystemQuad::create(), false);
		this->addChild(m_fields->m_shinyEffect);

		m_fields->m_shinyEffect->setID("shiny-effect"_spr);
		m_fields->m_shinyEffect->setVisible(m_fields->m_shinyReplay);
		m_fields->m_shinyEffect->setZOrder(9);
		
		m_fields->m_shinyEffect->addChild(shinyParticles);
		m_fields->m_shinyEffect->addChild(shinyTint);

		shinyParticles->setVisible(!Mod::get()->getSettingValue<bool>("disable-particles"));
		shinyTint->setVisible(!Mod::get()->getSettingValue<bool>("disable-tint"));

		shinyTint->setColor({ 255, 255, 220 });
		shinyTint->setOpacity(255);
		shinyTint->setBlendFunc(ccBlendFunc(GL_DST_COLOR,GL_ONE_MINUS_SRC_ALPHA));
		m_fields->m_debugShinyLabel->setAnchorPoint({0.f, 0.f});
		m_fields->m_debugShinyLabel->setZOrder(10);

		m_fields->m_oddsLabel->setAnchorPoint({0.f, 0.f});
		m_fields->m_oddsLabel->setScale(0.75);
		m_fields->m_oddsLabel->setOpacity(64);
		m_fields->m_oddsLabel->setZOrder(10);
		m_fields->m_oddsLabel->setVisible(Mod::get()->getSettingValue<bool>("show-odds-ingame"));

		m_fields->m_debugShinyLabel->setVisible(false); // DEBUG INFO
		this->addChild(m_fields->m_debugShinyLabel);
		this->addChild(m_fields->m_oddsLabel);
		return true;
	}
	
	float getOddsPercent() {
		return m_fields->m_levelComplete ? 100.f : PlayLayer::getCurrentPercent();
	}

	void resetLevel() {
		log::debug("resetting with %% of {}", getOddsPercent());
		
		checkLegalAttempt();
		m_fields->m_practiceSwitched = false;

		m_fields->m_odds = (getOddsPercent() >= 30) && m_fields->m_legalAttempt
			? (getOddsPercent() >= 50
				? m_fields->m_odds * (1.3 + (getOddsPercent()-50) / 50 * 0.7)
				: m_fields->m_odds /= 10)
			: 1.0;
		if (m_fields->m_odds > 1024.f) m_fields->m_odds = 1024.f;
		if (m_fields->m_odds < 1.f) m_fields->m_odds = 1.f;
		
		float shinyPull = INFINITY;
		if (m_gameState.m_currentProgress >= m_fields->m_cooldownProgress && m_fields->m_legalAttempt) {
			shinyPull = random::generate<float>(0.f, 8192.f);
			m_fields->m_cooldownProgress = random::generate<int>(1440, 3360);
		}

		m_fields->m_shinyAttempt = shinyPull < m_fields->m_odds;
		// m_fields->m_shinyAttempt = true; // DEBUG ALWAYS SHINY 
		m_fields->m_debugShinyLabel->setText(fmt::format("Shiny: {}\n{}\n{} in 8192\n{}s cooldown\n{}° shift", m_fields->m_shinyAttempt, shinyPull, m_fields->m_odds, (float) m_fields->m_cooldownProgress / 480, getHueShiftForLevel()));
		m_fields->m_shinyEffect->setVisible(m_fields->m_shinyAttempt || m_fields->m_shinyReplay);
		m_fields->m_legalAttempt = true;
		m_fields->m_oddsLabel->setText(m_fields->m_odds > 1.f
			? fmt::format("1 in {:.0f}", 8192 / m_fields->m_odds)
			: "");

		PlayLayer::resetLevel();
		m_fields->m_levelComplete = false;
		m_fields->m_previousStartProgress = m_gameState.m_currentProgress;
	}

	void destroyPlayer(PlayerObject* player, GameObject* object) {		
		PlayLayer::destroyPlayer(player, object);
		if (!player->m_isDead 
			&& m_anticheatSpike != object 
			&& !m_levelEndAnimationStarted 
			&& m_fields->m_legalAttempt) 
			m_fields->m_legalAttempt = false; 
	}

	void postUpdate(float dt) {
		PlayLayer::postUpdate(dt);
		if (m_ignoreDamage && m_fields->m_legalAttempt) {
			m_fields->m_legalAttempt = false;
		}

		if (m_fields->m_doVeryBrieflyDelayedReset) {
			resetLevel();
			m_fields->m_doVeryBrieflyDelayedReset = false;
		}
	}

	void levelComplete() {
		checkLegalAttempt();
		m_fields->m_cooldownProgress = 0;
		m_fields->m_levelComplete = true;

		if (!m_fields->m_shinyAttempt && m_fields->m_autohunt) {
			m_fields->m_doVeryBrieflyDelayedReset = true;
			return;
		}
		
		PlayLayer::levelComplete();
		if (!m_fields->m_shinyAttempt || !m_fields->m_legalAttempt) return;

		FMODAudioEngine::sharedEngine()->playEffect("shiny_collected.ogg"_spr);
		updateShinyCompletions(m_level);
	}

	void showCompleteText() {
		PlayLayer::showCompleteText();

		if (!m_fields->m_shinyAttempt) return;
		
		CCSprite* child;
		for (int i = 0; (child = getChildByType<CCSprite>(i)) != nullptr; i++) {
			if (isSpriteFrameName(child, "GJ_levelComplete_001.png")) {
				child->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_collected.png"_spr));
				break;
			}
		}
	}

	void updateColor(ccColor3B& color, float fadeTime, int colorID, bool blending, float opacity, ccHSVValue& copyHSV, int colorIDToCopy, bool copyOpacity, EffectGameObject* callerObject, int unk1, int unk2) {
		if (m_fields->m_shinyAttempt || m_fields->m_shinyReplay) {
			Color lol = Color(color);
			lol.applyH(getHueShiftForLevel());
			auto lol2 = lol.to3B();
			PlayLayer::updateColor(lol2, fadeTime, colorID, blending, opacity, copyHSV, colorIDToCopy, copyOpacity, callerObject, unk1, unk2);
			return;
		}
		PlayLayer::updateColor(color, fadeTime, colorID, blending, opacity, copyHSV, colorIDToCopy, copyOpacity, callerObject, unk1, unk2);		
	}

	void togglePracticeMode(bool practiceMode) {
		m_fields->m_practiceSwitched = true;
		PlayLayer::togglePracticeMode(practiceMode);
	}
};

#include <Geode/modify/GJEffectManager.hpp>
class $modify(HookedGJEffectManager, GJEffectManager) {

	PulseEffectAction* runPulseEffect(int targetID, bool targetGroup, float fadeInDuration, float holdDuration, float fadeOutDuration, PulseEffectType effectType, ccColor3B targetColor, ccHSVValue targetHSV, int copyID, bool mainOnly, bool detailOnly, bool exclusive, bool legacyHSV, int uniqueID, int controlID) {
		auto playLayer = static_cast<HookedPlayLayer*>(PlayLayer::get());
		if (playLayer != nullptr && (playLayer->m_fields->m_shinyAttempt || playLayer->m_fields->m_shinyReplay)) {
			Color lol = Color(targetColor);
			lol.applyH(playLayer->getHueShiftForLevel());
			targetColor = lol;
		}
		PulseEffectAction* ret = GJEffectManager::runPulseEffect(targetID, targetGroup, fadeInDuration, holdDuration, fadeOutDuration, effectType, targetColor, targetHSV, copyID, mainOnly, detailOnly, exclusive, legacyHSV, uniqueID, controlID);
		
		return ret;
	}
};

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

#include <Geode/modify/EndLevelLayer.hpp>
class $modify(HookedEndLevelLayer, EndLevelLayer) {
	void customSetup() {
		EndLevelLayer::customSetup();
		auto playLayer = modify_cast<HookedPlayLayer*>(m_playLayer);
		if (!playLayer->m_fields->m_shinyAttempt) {
			if (!playLayer->m_fields->m_legalAttempt) return;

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

		static_cast<CCSprite*>(m_mainLayer->getChildByID("level-complete-text"))->initWithSpriteFrameName("shiny_collected.png"_spr);
		
		auto background = static_cast<CCSprite*>(m_mainLayer->getChildByID("background"));
		static_cast<CCSprite*>(background->getChildByID("left-border"))->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_table_side_001.png"_spr));
		static_cast<CCSprite*>(background->getChildByID("right-border"))->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_table_side_001.png"_spr));
		static_cast<CCSprite*>(background->getChildByID("top-border"))->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_table_top_001.png"_spr));
		static_cast<CCSprite*>(background->getChildByID("bottom-border"))->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_table_bottom_001.png"_spr));
	}
};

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
		
		for (auto & [id, shinyData] : shinyCompletions) {
			if (id.length() < 3) continue;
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