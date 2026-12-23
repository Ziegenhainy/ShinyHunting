#include "Geode/utils/ColorCode.hpp"
#include "PlayLayer.hpp"
#include <Geode/binding/PlayLayer.hpp>
using namespace geode::prelude;

#include <Geode/modify/ParticleGameObject.hpp>
class $modify(HookedParticleGameObject, ParticleGameObject) {
    void applyParticleSettings(CCParticleSystemQuad* particle) {
        ParticleGameObject::applyParticleSettings(particle);
        if (m_particleUseObjectColor || m_hasUniformObjectColor) return;
        auto playLayer = modify_cast<HookedPlayLayer*>(PlayLayer::get());
        if (!playLayer || !(playLayer->m_fields->m_shinyAttempt || playLayer->m_fields->m_shinyReplay)) return;
        
        Color lol = Color(particle->getStartColor());
        Color lol2 = Color(particle->getEndColor());
        
        lol.applyH(playLayer->getHueShiftForLevel());
        lol2.applyH(playLayer->getHueShiftForLevel());

        lol.a = particle->getStartColor().a*255;
        lol2.a = particle->getEndColor().a*255;

        particle->setStartColor(lol);
        particle->setEndColor(lol2);
    }
};