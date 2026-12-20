#pragma once


#include <Geode/Utils.hpp>
#include <Geode/utils/random.hpp>
#include <Geode/Geode.hpp>
#include <Geode/loader/Priority.hpp>
#include <Geode/ui/Label.hpp>
#include "Geode/loader/Event.hpp"
#include "ccTypes.h"

using namespace geode::prelude;

#include <Geode/modify/PlayLayer.hpp>
class $modify(HookedPlayLayer, PlayLayer) {
	static void onModify(auto& self) {
		(void)self.setHookPriorityPre("PlayLayer::destroyPlayer", Priority::First);
	}

	void checkLegalAttempt();
	static const inline float MAX_ODDS = 512.f;
	struct Fields {
		random::Generator m_generator = random::Generator();
		CCNode* m_shinyEffect = CCNode::create();
		Label* m_debugShinyLabel = Label::create("Hello!", "chatFont.fnt");
		Label* m_oddsLabel = Label::create("1 in 8192", "chatFont.fnt");
		Label* m_bonusLabel = Label::create("4x roll at 69%", "goldFont.fnt");
		ListenerHandle m_mouseListener;
		ListenerHandle m_keyboardListener;
		float m_odds = 1.f;
		bool m_realInputLastFrame = false;
		int m_expectingRealInput = 0;
		bool m_shinyAttempt = false;
		bool m_legalAttempt = false;
		bool m_practiceSwitched = false;
		bool m_shinyReplay = false;
		bool m_autohunt = false;
		bool m_levelComplete = false;
		bool m_doVeryBrieflyDelayedReset = false;
		bool m_bonusAchieved = false;
		bool m_inlineBonus = false;
		bool m_sessionBan = false;
		bool m_botDetected = true;
		bool m_doingFadeOdds = false;
		int m_previousStartProgress = 0.0;
		int m_cooldownProgress = 2400;
		int m_bonusPercent = 0;
		int m_firstInputs[50] = {0};
		int m_inputIndex = 0;
	};
	
	float getHueShiftForLevel();
	bool init(GJGameLevel* level, bool dontCreateObjects);
	float getOddsPercent();
	void setupListeners();
	void resetLevel();
	void destroyPlayer(PlayerObject* player, GameObject* object);
	void postUpdate(float dt);
	void levelComplete();
	void showCompleteText();
	void updateColor(ccColor3B& color, float fadeTime, int colorID, bool blending, float opacity, ccHSVValue& copyHSV, int colorIDToCopy, bool copyOpacity, EffectGameObject* callerObject, int unk1, int unk2);
	void togglePracticeMode(bool practiceMode);
	void bonusLoseAnim();
	void registerPress();
};