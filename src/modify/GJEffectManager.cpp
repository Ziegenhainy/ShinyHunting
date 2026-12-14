#include "Geode/utils/ColorCode.hpp"
#include "PlayLayer.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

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