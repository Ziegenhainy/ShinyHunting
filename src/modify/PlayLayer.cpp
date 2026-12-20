#include "PlayLayer.hpp"
#include "Geode/cocos/actions/CCActionInterval.h"
#include "Geode/utils/ColorCode.hpp"
#include "../classes/shinySaveManager.hpp"
#include <climits>
#include <fmt/format.h>

using namespace geode::prelude;


void HookedPlayLayer::checkLegalAttempt() {
    m_fields->m_legalAttempt = 
        m_fields->m_legalAttempt
        && !m_fields->m_sessionBan
        && !Mod::get()->getSettingValue<bool>("disable-shiny")
        && (m_level->m_normalPercent.value() == 100 || !Mod::get()->getSettingValue<bool>("leaderboard-safety"))
        && !m_fields->m_shinyReplay
        && !m_isPracticeMode 
        && !m_fields->m_practiceSwitched
        && !m_isTestMode
        && !m_ignoreDamage
        && !m_isPlatformer // idk how this would work yet, sort of a weird case
        && !m_fields->m_previousStartProgress
        && m_level->m_levelType != GJLevelType::Editor;
}

float HookedPlayLayer::getHueShiftForLevel() {
    m_fields->m_generator.seed(m_level->m_levelID);
    return m_fields->m_generator.generate<float>(90, 270);
}


bool HookedPlayLayer::init(GJGameLevel* level, bool dontCreateObjects) {
    setupListeners();
    if (level->getUserFlag("shiny-replay"_spr)) {
        m_fields->m_shinyReplay = true;
        level->setUserFlag("shiny-replay"_spr, false);
    }

    
    if (!PlayLayer::init(level, dontCreateObjects)) return false;
    m_fields->m_inlineBonus = Mod::get()->getSettingValue<std::string>("bonus-style") == "/x%";

    // ShinySaveManager::get()->updateShinyCompletions(level);
    // ShinySaveManager::get()->removeShiny(fmt::to_string(level->m_levelID.value()));

    log::debug("{} id", level->m_levelID);
    auto shinyTint = CCLayerColor::create();
    auto shinyParticles = GameToolbox::particleFromString("1000a-1a1a0.3a25a180a180a5a5a200a100a0a0a0a0a0a0a4a2a360a0a1a0a0.886275a0a0a0a1a0a0a1a0a0a0.670588a0a0.901961a0a0.956863a0a1a0a0a0a0a0a0a0a0a0a0a0a0a2a1a0a0a0a4a0a0a0a0a0a0a0a0a0a0a0a0a0a0", CCParticleSystemQuad::create(), false);
    
    shinyParticles->setPosVar(CCDirector::get()->getWinSize() / 2);
    this->addChild(m_fields->m_shinyEffect);
    
    m_fields->m_shinyEffect->setID("shiny-effect"_spr);
    m_fields->m_shinyEffect->setVisible(m_fields->m_shinyReplay);
    m_fields->m_shinyEffect->setZOrder(9);
    
    m_fields->m_shinyEffect->addChild(shinyParticles);
    m_fields->m_shinyEffect->addChild(shinyTint);
    
    shinyParticles->setPosition(CCDirector::get()->getWinSize() / 2);
    shinyParticles->setVisible(!Mod::get()->getSettingValue<bool>("disable-particles"));
    shinyTint->setVisible(!Mod::get()->getSettingValue<bool>("disable-tint"));

    shinyTint->setColor({ 255, 255, 220 });
    shinyTint->setOpacity(255);
    shinyTint->setBlendFunc(ccBlendFunc(GL_DST_COLOR,GL_ONE_MINUS_SRC_ALPHA));
    m_fields->m_debugShinyLabel->setAnchorPoint({0.f, 0.f});
    m_fields->m_debugShinyLabel->setZOrder(10);

    auto oddsPosition = Mod::get()->getSettingValue<std::string>("odds-position");
    
    auto anchorX = 0.f;
    auto anchorY = 0.f;
    if (oddsPosition == "bottom-right" || oddsPosition == "top-right") {
        m_fields->m_oddsLabel->setPositionX(getContentWidth());
        anchorX = 1.f;
    }
    
    if (oddsPosition == "top-left" || oddsPosition == "top-right") {
        m_fields->m_oddsLabel->setPositionY(getContentHeight());
        anchorY = 1.f;
    }
    
    m_fields->m_oddsLabel->setAnchorPoint({anchorX, anchorY});
    m_fields->m_oddsLabel->setScale(0.75);
    m_fields->m_oddsLabel->setOpacity(64);
    m_fields->m_oddsLabel->setZOrder(10);
    m_fields->m_oddsLabel->setVisible(Mod::get()->getSettingValue<bool>("show-odds-ingame"));
    auto oddsFontSetting = Mod::get()->getSettingValue<std::string>("odds-font");
    
    if (oddsFontSetting == "Pusab") {
        m_fields->m_oddsLabel->setScale(0.4);
        m_fields->m_oddsLabel->setFont("bigFont.fnt");
    } else if (oddsFontSetting == "Gold Pusab") {
        m_fields->m_oddsLabel->setScale(0.5);
        m_fields->m_oddsLabel->setFont("goldFont.fnt");
    }

    m_fields->m_debugShinyLabel->setVisible(false); // DEBUG INFO
    this->addChild(m_fields->m_debugShinyLabel);
    this->addChild(m_fields->m_oddsLabel);
    this->addChild(m_fields->m_bonusLabel);

    if (m_fields->m_inlineBonus) {
        m_fields->m_bonusLabel->setScale(0.6f);
        m_fields->m_bonusLabel->setAnchorPoint({0.f,0.5});
    } else {        
        m_fields->m_bonusLabel->setPosition(getContentWidth() / 2, getContentHeight()-20);
        m_fields->m_bonusLabel->setScale(0.4f);
    }
    

    m_fields->m_bonusLabel->setZOrder(10);
    m_fields->m_bonusLabel->setVisible(false);
    return true;
}

float HookedPlayLayer::getOddsPercent() {
    return m_fields->m_levelComplete ? 100.f : PlayLayer::getCurrentPercent();
}

void HookedPlayLayer::setupListeners() {
    m_fields->m_keyboardListener = KeyboardInputEvent().listen([this](KeyboardInputData a){
        if (a.action != KeyboardInputData::Action::Repeat) {
            log::debug("meow");
            m_fields->m_realInputLastFrame = true;
        }
        return ListenerResult::Propagate;
    });

    m_fields->m_mouseListener = MouseInputEvent().listen([this](MouseInputData a) {
        log::debug("mmrroow");
        m_fields->m_realInputLastFrame = true;
        return ListenerResult::Propagate;
    });
    

    // listener.leak();
    // listener2.leak();
}

void HookedPlayLayer::resetLevel() {
    log::debug("resetting with %% of {}", getOddsPercent());
    checkLegalAttempt();
    if (m_fields->m_levelComplete && Mod::get()->getSettingValue<bool>("no-fixed-camera-on-reset") && m_fields->m_legalAttempt) {
        m_freezeStartCamera = false;
    }
    m_fields->m_practiceSwitched = false;
    m_fields->m_inputIndex = 0;
    m_fields->m_botDetected = true;

    m_fields->m_odds = (getOddsPercent() >= 30) && m_fields->m_legalAttempt
        ? (getOddsPercent() >= 50 && !m_fields->m_shinyAttempt
            ? m_fields->m_odds * (1.3 + (getOddsPercent()-50) / 50 * 0.7)
            : m_fields->m_odds /= 10)
        : 1.0;
    if (m_fields->m_bonusAchieved) m_fields->m_odds *= 1.5;
    if (m_fields->m_odds > MAX_ODDS) m_fields->m_odds = MAX_ODDS;
    if (m_fields->m_odds < 1.f) m_fields->m_odds = 1.f;
    
    float shinyPull = INFINITY;
    int bonusPull = INT_MAX;
    if (m_gameState.m_currentProgress >= m_fields->m_cooldownProgress && m_fields->m_legalAttempt) {
        shinyPull = random::generate<float>(0.f, 8192.f);
        bonusPull = m_fields->m_odds >= MAX_ODDS
            ? 0
            : m_fields->m_odds > 1.0 
            ? random::generate<int>(0,5) 
            : INT_MAX;
        if (m_fields->m_bonusAchieved) shinyPull /= 4;
        if (m_fields->m_levelComplete) shinyPull /= 2;
        m_fields->m_cooldownProgress = random::generate<int>(1440, 3360);
    }

    m_fields->m_bonusAchieved = false;
    m_fields->m_shinyAttempt = shinyPull < m_fields->m_odds;
    m_fields->m_bonusPercent = bonusPull == 0 && !m_fields->m_shinyAttempt && !Mod::get()->getSettingValue<bool>("no-bonus") ? random::generate<int>(50,96) : 0;
    // m_fields->m_shinyAttempt = true; // DEBUG ALWAYS SHINY 
    m_fields->m_debugShinyLabel->setText(fmt::format("Shiny: {}\n{}\n{} in 8192\n{}s cooldown\n{}° shift", m_fields->m_shinyAttempt, shinyPull, m_fields->m_odds, (float) m_fields->m_cooldownProgress / 480, getHueShiftForLevel()));
    m_fields->m_shinyEffect->setVisible(m_fields->m_shinyAttempt || m_fields->m_shinyReplay);
    m_fields->m_bonusLabel->setVisible(m_fields->m_bonusPercent);
    m_fields->m_bonusLabel->stopAllActions();
    m_fields->m_bonusLabel->setColor({255,255,255});
    m_fields->m_bonusLabel->setOpacity(255);
    
    m_fields->m_bonusLabel->setText(m_fields->m_inlineBonus 
        ? fmt::format("/{}%", m_fields->m_bonusPercent)
        : fmt::format("Bonus roll at {}%", m_fields->m_bonusPercent));
    m_fields->m_legalAttempt = true;
    m_fields->m_oddsLabel->setText(m_fields->m_odds > 1.f
        ? fmt::format("1 in {:.0f}", ceil(8192 / m_fields->m_odds))
        : "");
    if (m_fields->m_odds == HookedPlayLayer::MAX_ODDS) {
        m_fields->m_oddsLabel->setColor({ 255, 255, 0 });
    } else {
        m_fields->m_oddsLabel->setColor({ 255, 255, 255});
    }
    m_fields->m_oddsLabel->stopAllActions();
    m_fields->m_oddsLabel->setOpacity(64);
    m_fields->m_doingFadeOdds = false;

    PlayLayer::resetLevel();
    m_fields->m_levelComplete = false;
    m_fields->m_previousStartProgress = m_gameState.m_currentProgress;
}

void HookedPlayLayer::destroyPlayer(PlayerObject* player, GameObject* object) {		
    PlayLayer::destroyPlayer(player, object);
    if (!m_playerDied
        && m_anticheatSpike != object 
        && !m_levelEndAnimationStarted 
        && m_fields->m_legalAttempt) {
        m_fields->m_sessionBan = true;
        checkLegalAttempt(); 
        return;
    }
    
    if (!m_fields->m_bonusPercent || object == m_anticheatSpike) return;

    if (getCurrentPercentInt() == m_fields->m_bonusPercent) {
        m_fields->m_bonusAchieved = true;
        m_fields->m_bonusLabel->setColor({0,255,0});
        m_fields->m_bonusLabel->runAction(CCTintTo::create(0.5, 255,255,255));
        if (!m_fields->m_inlineBonus) m_fields->m_bonusLabel->setText("Bonus roll get!");
        m_fields->m_bonusLabel->runAction(CCFadeTo::create(0.5, 0));
        FMODAudioEngine::sharedEngine()->playEffect("gold01.ogg");
    } else {
        bonusLoseAnim();
    };
}

void HookedPlayLayer::postUpdate(float dt) {
    PlayLayer::postUpdate(dt);
    if (Mod::get()->getSettingValue<bool>("odds-fade") && m_gameState.m_currentProgress >= 2400 && !m_fields->m_doingFadeOdds) {
        m_fields->m_oddsLabel->runAction(CCFadeTo::create(1.0, 0));
        m_fields->m_doingFadeOdds = true;
    }

    if (m_fields->m_expectingRealInput) {
        if (!--m_fields->m_expectingRealInput && !m_fields->m_realInputLastFrame) m_fields->m_sessionBan = true;
    } else {
        m_fields->m_realInputLastFrame = false;
    }

    if (m_ignoreDamage && m_fields->m_legalAttempt) {
        m_fields->m_legalAttempt = false;
    }

    if (m_fields->m_inlineBonus && m_fields->m_bonusPercent) {
        m_fields->m_bonusLabel->setPosition(m_percentageLabel->getPositionX()+m_percentageLabel->getScaledContentWidth() / (m_progressBar->isVisible()?1:2), m_percentageLabel->getPositionY());
    }

    if (m_fields->m_bonusPercent && m_fields->m_bonusPercent < getCurrentPercentInt()) {
        m_fields->m_bonusPercent = 0;
        bonusLoseAnim();
    }

    if (m_fields->m_doVeryBrieflyDelayedReset) {
        resetLevel();
        m_fields->m_doVeryBrieflyDelayedReset = false;
    }

    
}

void HookedPlayLayer::levelComplete() {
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
    ShinySaveManager::get()->updateShinyCompletions(m_level);
}

void HookedPlayLayer::showCompleteText() {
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

void HookedPlayLayer::updateColor(ccColor3B& color, float fadeTime, int colorID, bool blending, float opacity, ccHSVValue& copyHSV, int colorIDToCopy, bool copyOpacity, EffectGameObject* callerObject, int unk1, int unk2) {
    if (m_fields->m_shinyAttempt || m_fields->m_shinyReplay) {
        Color lol = Color(color);
        lol.applyH(getHueShiftForLevel());
        auto lol2 = lol.to3B();
        PlayLayer::updateColor(lol2, fadeTime, colorID, blending, opacity, copyHSV, colorIDToCopy, copyOpacity, callerObject, unk1, unk2);
        return;
    }
    PlayLayer::updateColor(color, fadeTime, colorID, blending, opacity, copyHSV, colorIDToCopy, copyOpacity, callerObject, unk1, unk2);		
}

void HookedPlayLayer::togglePracticeMode(bool practiceMode) {
    m_fields->m_practiceSwitched = true;
    PlayLayer::togglePracticeMode(practiceMode);
}

void HookedPlayLayer::bonusLoseAnim() {
    m_fields->m_bonusLabel->setColor({255,0,0});
    m_fields->m_bonusLabel->runAction(CCTintTo::create(0.5, 255,255,255));
    m_fields->m_bonusLabel->runAction(CCFadeTo::create(0.5, 0));
    if (!m_fields->m_inlineBonus) m_fields->m_bonusLabel->setText("Bonus roll lose!");
}

void HookedPlayLayer::registerPress() {
    log::debug("press Registered!");
    if (!m_fields->m_realInputLastFrame && m_gameState.m_currentProgress >= 10) m_fields->m_expectingRealInput = 4;

    if (m_fields->m_inputIndex >= 50) return;

    if (m_fields->m_botDetected && m_fields->m_firstInputs[m_fields->m_inputIndex] != m_gameState.m_currentProgress) m_fields->m_botDetected = false;

    m_fields->m_firstInputs[m_fields->m_inputIndex] = m_gameState.m_currentProgress;

    // log::debug("Input: {} @{}", m_fields->m_inputIndex, m_gameState.m_currentProgress);

    m_fields->m_inputIndex++;

    if (m_fields->m_inputIndex >= 50 && m_fields->m_botDetected) m_fields->m_sessionBan = true;
}