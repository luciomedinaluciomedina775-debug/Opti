#include <Geode/Bindings.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/CCParticleSystem.hpp>

using namespace geode::prelude;

static bool shouldHideParticles() {
    return Mod::get()->getSettingValue<bool>("hide-particles");
}

static bool shouldReduceGlow() {
    return Mod::get()->getSettingValue<bool>("reduce-glow");
}

class $modify(PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects))
            return false;

        if (shouldHideParticles()) {
            for (auto child : CCArrayExt<CCNode*>(m_objectLayer->getChildren())) {
                if (auto particles = typeinfo_cast<CCParticleSystem*>(child)) {
                    particles->setVisible(false);
                }
            }
        }

        return true;
    }
};

class $modify(CCParticleSystem) {
    bool init() {
        if (!CCParticleSystem::init())
            return false;

        if (shouldReduceGlow()) {
            this->setOpacity(90);
        }

        return true;
    }
};
