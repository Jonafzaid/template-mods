#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <random>
#include <cmath>
#include <string>

using namespace geode::prelude;

namespace ChaosState {
    bool crazyClickMove = false;
    bool randomVehicleOnJump = false;
    bool cursedSpiderClick = false;
    bool shakeOnJump = false;
    bool colorOnJump = false;
    bool rotateOnJump = false;
    bool zoomOnJump = false;
    bool chameleonJump = false;

    void resetAll() {
        crazyClickMove = false;
        randomVehicleOnJump = false;
        cursedSpiderClick = false;
        shakeOnJump = false;
        colorOnJump = false;
        rotateOnJump = false;
        zoomOnJump = false;
        chameleonJump = false;
    }
}

class $modify(ChaosPlayer, PlayerObject) {
    void pushButton(PlayerButton btn) {
        PlayerObject::pushButton(btn);
        if (btn != PlayerButton::Jump) return;

        static std::random_device rd;
        static std::mt19937 gen(rd());

        if (ChaosState::crazyClickMove) {
            std::uniform_real_distribution<float> impulse(-12.0f, 18.0f);
            this->m_yVelocity += impulse(gen);
        }
        if (ChaosState::cursedSpiderClick) {
            this->spiderTestJump(true);
        }
        if (ChaosState::colorOnJump) {
            std::uniform_int_distribution<int> col(0, 255);
            this->setColor({(GLubyte)col(gen), (GLubyte)col(gen), (GLubyte)col(gen)});
        }
        if (ChaosState::chameleonJump) {
            this->setOpacity(this->getOpacity() > 100 ? 40 : 255);
        }
        if (ChaosState::randomVehicleOnJump) {
            std::uniform_int_distribution<int> veh(1, 7);
            int v = veh(gen);
            if (v == 1) this->toggleFlyMode(true, true);
            else if (v == 2) this->toggleRollMode(true, true);
            else if (v == 3) this->toggleBirdMode(true, true);
            else if (v == 4) this->toggleDartMode(true, true);
            else if (v == 5) this->toggleRobotMode(true, true);
            else if (v == 6) this->toggleSpiderMode(true, true);
            else this->toggleSwingMode(true, true);
        }
        if (auto pl = PlayLayer::get()) {
            if (ChaosState::shakeOnJump) pl->shakeCamera(0.25f, 10.0f, 0.0f);
            if (ChaosState::rotateOnJump) pl->setRotation(pl->getRotation() + 15.0f);
            if (ChaosState::zoomOnJump) {
                std::uniform_real_distribution<float> zm(0.7f, 1.5f);
                pl->setScale(zm(gen));
            }
        }
    }
};

class $modify(MegaChaosPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* m_hudLabel = nullptr;
        std::string m_lastEffectText = "";
        float m_activeEffectTimer = 0.0f;

        float m_timer = 0.0f;
        float m_overrideInterval = -1.0f;
        float m_effectClock = 0.0f;
        float m_subTimer = 0.0f;
        bool m_drunkCam = false;
        bool m_dvdMode = false;
        float m_dvdX = 0.0f;
        float m_dvdY = 0.0f;
        float m_dvdVX = 90.0f;
        float m_dvdVY = 70.0f;
        bool m_unstableGrav = false;
        bool m_rainbowIcon = false;
        bool m_permaQuake = false;
        bool m_breathZoom = false;
        bool m_spin360 = false;
        bool m_jellyScreen = false;
        bool m_blinkPlayer = false;
        bool m_soundLoop = false;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        auto winSize = CCDirector::get()->getWinSize();
        m_fields->m_hudLabel = CCLabelBMFont::create("Chaos GD Activo", "bigFont.fnt");
        m_fields->m_hudLabel->setPosition({winSize.width / 2.0f, winSize.height - 28.0f});
        m_fields->m_hudLabel->setScale(0.42f);
        m_fields->m_hudLabel->setZOrder(999);
        this->addChild(m_fields->m_hudLabel);

        return true;
    }

    float getCurrentCooldown() {
        if (m_fields->m_overrideInterval > 0.0f) return m_fields->m_overrideInterval;
        return static_cast<float>(Mod::get()->getSettingValue<double>("cooldown"));
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        if (Mod::get()->getSettingValue<bool>("reset-on-death")) {
            cleanAllEffects();
        }
    }

    void onQuit() {
        cleanAllEffects();
        PlayLayer::onQuit();
    }

    void cleanAllEffects() {
        ChaosState::resetAll();
        m_fields->m_activeEffectTimer = 0.0f;
        m_fields->m_drunkCam = false;
        m_fields->m_dvdMode = false;
        m_fields->m_unstableGrav = false;
        m_fields->m_rainbowIcon = false;
        m_fields->m_permaQuake = false;
        m_fields->m_breathZoom = false;
        m_fields->m_spin360 = false;
        m_fields->m_jellyScreen = false;
        m_fields->m_blinkPlayer = false;
        m_fields->m_soundLoop = false;

        this->setRotation(0.0f);
        this->setScale(1.0f);
        this->setSkewX(0.0f);
        this->setSkewY(0.0f);
        this->setPosition({0.0f, 0.0f});
        CCDirector::get()->getScheduler()->setTimeScale(1.0f);
        FMODAudioEngine::sharedEngine()->setEffectsVolume(1.0f);

        if (m_player1) {
            m_player1->setVisible(true);
            m_player1->setOpacity(255);
            m_player1->setScaleX(1.0f);
            m_player1->setScaleY(1.0f);
            m_player1->setScale(1.0f);
            m_player1->setRotation(0.0f);
            m_player1->m_gravityMod = 1.0f;
        }
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (!Mod::get()->getSettingValue<bool>("enabled")) {
            if (m_fields->m_hudLabel) m_fields->m_hudLabel->setVisible(false);
            return;
        }
        if (m_fields->m_hudLabel) m_fields->m_hudLabel->setVisible(true);
        if (m_isPaused || !m_player1 || m_player1->m_isDead) return;

        m_fields->m_effectClock += dt;
        m_fields->m_subTimer += dt;

        if (m_fields->m_activeEffectTimer > 0.0f) {
            m_fields->m_activeEffectTimer -= dt;
            if (m_fields->m_activeEffectTimer <= 0.0f) {
                cleanAllEffects();
            }
        }

        if (m_fields->m_drunkCam) this->setRotation(std::sin(m_fields->m_effectClock * 3.0f) * 14.0f);
        if (m_fields->m_spin360) this->setRotation(this->getRotation() + 45.0f * dt);
        if (m_fields->m_breathZoom) this->setScale(1.0f + std::sin(m_fields->m_effectClock * 2.5f) * 0.35f);
        if (m_fields->m_jellyScreen) {
            this->setScaleX(1.0f + std::sin(m_fields->m_effectClock * 5.0f) * 0.25f);
            this->setScaleY(1.0f + std::cos(m_fields->m_effectClock * 5.0f) * 0.25f);
        }
        if (m_fields->m_dvdMode) {
            m_fields->m_dvdX += m_fields->m_dvdVX * dt;
            m_fields->m_dvdY += m_fields->m_dvdVY * dt;
            if (m_fields->m_dvdX > 110.0f || m_fields->m_dvdX < -110.0f) m_fields->m_dvdVX *= -1.0f;
            if (m_fields->m_dvdY > 65.0f || m_fields->m_dvdY < -65.0f) m_fields->m_dvdVY *= -1.0f;
            this->setPosition({m_fields->m_dvdX, m_fields->m_dvdY});
        }
        if (m_fields->m_rainbowIcon) {
            GLubyte r = (GLubyte)((std::sin(m_fields->m_effectClock * 6.0f) + 1.0f) * 127);
            GLubyte g = (GLubyte)((std::sin(m_fields->m_effectClock * 6.0f + 2.0f) + 1.0f) * 127);
            GLubyte b = (GLubyte)((std::sin(m_fields->m_effectClock * 6.0f + 4.0f) + 1.0f) * 127);
            m_player1->setColor({r, g, b});
        }
        if (m_fields->m_permaQuake) this->shakeCamera(0.15f, 6.0f, 0.0f);

        if (m_fields->m_subTimer >= 1.0f) {
            m_fields->m_subTimer = 0.0f;
            if (m_fields->m_blinkPlayer) m_player1->setVisible(!m_player1->isVisible());
            if (m_fields->m_soundLoop) FMODAudioEngine::sharedEngine()->playEffect("playSound_01.ogg");
            if (m_fields->m_unstableGrav && ((int)m_fields->m_effectClock % 2 == 0)) {
                m_player1->flipGravity(!m_player1->m_isUpsideDown, true);
            }
        }

        float cd = getCurrentCooldown();
        m_fields->m_timer += dt;

        if (m_fields->m_activeEffectTimer > 0.0f && m_fields->m_hudLabel) {
            int activeRem = static_cast<int>(std::ceil(m_fields->m_activeEffectTimer));
            if (activeRem < 1) activeRem = 1;
            m_fields->m_hudLabel->setColor({255, 220, 0});
            m_fields->m_hudLabel->setScale(0.50f);
            std::string activeStr = m_fields->m_lastEffectText + " (" + std::to_string(activeRem) + "s)";
            m_fields->m_hudLabel->setString(activeStr.c_str());
        } else if (m_fields->m_hudLabel) {
            int rem = static_cast<int>(std::ceil(cd - m_fields->m_timer));
            if (rem < 0) rem = 0;
            m_fields->m_hudLabel->setColor({255, 255, 255});
            m_fields->m_hudLabel->setScale(0.38f);
            std::string countStr = "Proximo caos en: " + std::to_string(rem) + "s";
            m_fields->m_hudLabel->setString(countStr.c_str());
        }

        if (m_fields->m_timer >= cd) {
            m_fields->m_timer = 0.0f;
            m_fields->m_overrideInterval = -1.0f;
            triggerIngeniousEffect();
        }
    }

    void triggerIngeniousEffect() {
        cleanAllEffects();

        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(1, 105);

        int id = dist(gen);
        std::string msg = "Efecto #" + std::to_string(id);

        switch (id) {
            case 1: this->setScaleX(0.42f); this->setScaleY(1.0f); msg = "Modo TikTok Vertical"; break;
            case 2: this->setScaleX(1.0f); this->setScaleY(0.55f); msg = "Modo Cine Panoramico"; break;
            case 3: this->setScale(0.45f); this->setPosition({-130.0f, -70.0f}); m_player1->setColor({155, 188, 15}); msg = "Modo Game Boy"; break;
