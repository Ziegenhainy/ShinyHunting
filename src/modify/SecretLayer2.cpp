#include "../classes/shinySaveManager.hpp"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"

using namespace geode::prelude;


#include <Geode/modify/SecretLayer2.hpp>
class $modify(HookedSecretLayer2, SecretLayer2) {
    bool init() {
        if (!SecretLayer2::init()) return false;
        
        if (ShinySaveManager::get()->shinyCompletions.contains("3001")) {
			auto shinyParticles = GameToolbox::particleFromString("1000a-1a3a2a5a-180a180a0a0a10a10a0a0a20a0a0a0a0a0a21a0a0.733333a0a0.937255a0a0.988235a0a1a0a8a4a0a0a1a0a0.882353a0a0a0a0a0a0a0a0a0a4a4a20a0a0a0a1a2a1a0a0a0a4a0a0a0a0a0a0a0a0a0a0a0a0a0a0", CCParticleSystemQuad::create(), false);
            m_secretLevelButton->addChild(shinyParticles);
            for (auto label : m_secretLevelLabels->asExt()) {
                if (auto labelButCorrect = typeinfo_cast<CCLabelBMFont*>(label)) {
                    labelButCorrect->setFntFile("goldFont.fnt");
                    labelButCorrect->setScale(labelButCorrect->getScale()*1.25);
                }
            }
            shinyParticles->setPosition(m_secretLevelButton->getContentSize()/2);

            auto shinyPlaySprite = CircleButtonSprite::createWithSpriteFrameName(
				"shiny_play.png"_spr,
				1.f,
				CircleBaseColor::Green,
				CircleBaseSize::Tiny
			);

			auto shinyPlayBtn = CCMenuItemExt::createSpriteExtra(
				shinyPlaySprite, 
				[this](CCMenuItemSpriteExtra*){
					GameLevelManager::get()->getMainLevel(3001, true)->setUserFlag("shiny-replay"_spr);
					onSecretLevel(this);
				}
			);
			
			getChildByID("menu")->addChild(shinyPlayBtn);
			shinyPlayBtn->setPosition(m_secretLevelButton->getPositionX(), m_secretLevelButton->getPositionY()-35);
        }

        return true;
    }
};