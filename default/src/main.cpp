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
            case 4: this->setScale(0.55f); m_fields->m_dvdMode = true; msg = "Protector de Pantalla DVD"; break;
case 5: ChaosState::crazyClickMove = true; msg = "Cubo Loco al hacer clic"; break;
case 6: m_fields->m_unstableGrav = true; msg = "Gravedad Inestable cada 2s"; break;
case 7: ChaosState::randomVehicleOnJump = true; msg = "Ruleta de Vehiculos al saltar"; break;
case 8: ChaosState::cursedSpiderClick = true; msg = "Controles Malditos (Arana al clic)"; break;
case 9: m_player1->setScale(2.3f); msg = "Icono Gigante"; break;
case 10: m_player1->setScale(0.35f); msg = "Icono Microscopico"; break;
case 11: m_player1->setScaleX(1.8f); m_player1->setScaleY(0.4f); msg = "Icono Panqueque"; break;
case 12: m_player1->setScaleX(0.4f); m_player1->setScaleY(1.9f); msg = "Icono Fideo"; break;
case 13: m_fields->m_rainbowIcon = true; msg = "Disco 80s Arcoiris"; break;
case 14: m_fields->m_permaQuake = true; msg = "Terremoto Continuo"; break;
case 15: m_fields->m_drunkCam = true; msg = "Camara Borracha"; break;
case 16: m_fields->m_breathZoom = true; msg = "Zoom Respiracion"; break;
case 17: m_fields->m_spin360 = true; msg = "Giroscopio Roto 360"; break;
case 18: this->setScale(2.2f); msg = "Vision de Tunel"; break;
case 19: this->setScale(0.4f); msg = "Vista Satelital"; break;
case 20: this->setScaleX(-1.0f); msg = "Modo Espejo Horizontal"; break;
case 21: this->setScaleY(-1.0f); msg = "Modo Espejo Vertical"; break;
case 22: this->setRotation(180.0f); msg = "Pantalla de Cabeza"; break;
case 23: this->setRotation(90.0f); msg = "Modo Cuello Torcido (90)"; break;
case 24: this->setSkewX(22.0f); msg = "Perspectiva Star Wars"; break;
case 25: m_fields->m_jellyScreen = true; msg = "Efecto Gelatina"; break;
case 26: m_fields->m_blinkPlayer = true; msg = "Apagon Intermitente"; break;
case 27: m_player1->setVisible(false); msg = "Fantasma Total (Invisible)"; break;
case 28: m_player1->setOpacity(65); msg = "Modo Espectro"; break;
case 29: m_player1->toggleFlyMode(true, true); msg = "Modo Nave"; break;
case 30: m_player1->toggleRollMode(true, true); msg = "Modo Bola"; break;
case 31: m_player1->toggleBirdMode(true, true); msg = "Modo UFO"; break;
case 32: m_player1->toggleDartMode(true, true); msg = "Modo Wave"; break;
case 33: m_player1->toggleRobotMode(true, true); msg = "Modo Robot"; break;
case 34: m_player1->toggleSpiderMode(true, true); msg = "Modo Arana"; break;
case 35: m_player1->toggleSwingMode(true, true); msg = "Modo Swing (2.2)"; break;
case 36:
m_player1->toggleFlyMode(false, false); m_player1->toggleRollMode(false, false);
m_player1->toggleBirdMode(false, false); m_player1->toggleDartMode(false, false);
m_player1->toggleRobotMode(false, false); m_player1->toggleSpiderMode(false, false);
m_player1->toggleSwingMode(false, false); msg = "Volver a Cubo Clasico"; break;
case 37: this->toggleDualMode(nullptr, true, m_player1, true); msg = "Modo Dual"; break;
case 38: this->toggleDualMode(nullptr, false, m_player1, true); msg = "Quitar Modo Dual"; break;
case 39: m_player1->togglePlayerScale(true, true); msg = "Modo Mini"; break;
case 40: m_player1->togglePlayerScale(false, true); msg = "Tamano Normal"; break;
case 41: m_player1->flipGravity(!m_player1->m_isUpsideDown, true); msg = "Invertir Gravedad"; break;
case 42: CCDirector::get()->getScheduler()->setTimeScale(0.5f); msg = "Camara Lenta Matrix (0.5x)"; break;
case 43: CCDirector::get()->getScheduler()->setTimeScale(0.7f); msg = "Modo Tortuga (0.7x)"; break;
case 44: CCDirector::get()->getScheduler()->setTimeScale(1.5f); msg = "Turbo 1.5x"; break;
case 45: CCDirector::get()->getScheduler()->setTimeScale(2.0f); msg = "Hipervelocidad 2.0x"; break;
case 46: CCDirector::get()->getScheduler()->setTimeScale(1.0f); msg = "Velocidad Normal (1.0x)"; break;
case 47: this->pauseGame(false); msg = "Pausa Tactica"; break;
case 48: m_player1->pushButton(PlayerButton::Jump); msg = "Salto Automatico"; break;
case 49: m_player1->releaseButton(PlayerButton::Jump); msg = "Soltar Todo"; break;
case 50: m_player1->m_yVelocity = 16.0f; msg = "Impulso Supersonico"; break;
case 51: m_player1->m_yVelocity = -18.0f; msg = "Caida Libre"; break;
case 52: m_player1->m_yVelocity = -25.0f; msg = "Orbe Negro Falso"; break;
case 53: FMODAudioEngine::sharedEngine()->playEffect("explode_11.ogg"); msg = "Susto de Muerte"; break;
case 54: FMODAudioEngine::sharedEngine()->playEffect("coin.ogg"); msg = "Moneda Secreta Falsa"; break;
case 55: FMODAudioEngine::sharedEngine()->playEffect("secretKey.ogg"); msg = "Llave Secreta Falsa"; break;
case 56: FMODAudioEngine::sharedEngine()->playEffect("chest07.ogg"); msg = "Cofre Abierto"; break;
case 57: m_fields->m_soundLoop = true; msg = "Sonido de Orbe en Loop"; break;
case 58: FMODAudioEngine::sharedEngine()->setEffectsVolume(0.0f); msg = "Silencio Incomodo"; break;
case 59: FMODAudioEngine::sharedEngine()->setEffectsVolume(1.0f); msg = "Volumen al Maximo"; break;
case 60: m_player1->toggleRollMode(true, true); m_player1->setVisible(false); msg = "Icono Invisibola"; break;
case 61: m_player1->toggleDartMode(true, true); m_player1->setScale(2.0f); msg = "Wave Gigante"; break;
case 62: m_player1->toggleFlyMode(true, true); m_player1->setScale(0.4f); msg = "Nave Microscopica"; break;
case 63: m_player1->spiderTestJump(true); m_player1->spiderTestJump(true); msg = "Arana Loca"; break;
case 64: m_player1->m_gravityMod = 0.5f; msg = "Gravedad Lunar"; break;
case 65: m_player1->m_gravityMod = 1.8f; msg = "Gravedad de Jupiter"; break;
case 66: m_player1->m_gravityMod = 1.0f; msg = "Gravedad Normal"; break;
case 67: this->setPosition({-90.0f, 0.0f}); msg = "Camara Adelantada"; break;
case 68: this->setPosition({110.0f, 0.0f}); msg = "Camara Atrasada (Cuidado)"; break;
case 69: ChaosState::shakeOnJump = true; msg = "Pantalla Temblorosa al Saltar"; break;
case 70: ChaosState::colorOnJump = true; msg = "Cambio de Color al Saltar"; break;
case 71: ChaosState::rotateOnJump = true; msg = "Rotacion al Saltar (+15)"; break;
case 72: ChaosState::zoomOnJump = true; msg = "Zoom al Saltar"; break;
case 73: ChaosState::chameleonJump = true; msg = "Icono Camaleon al Saltar"; break;
case 74: m_player1->toggleGhostEffect(GhostType::Enabled); msg = "Estela Fantasma Activada"; break;
case 75: m_player1->toggleGhostEffect(GhostType::Disabled); msg = "Estela Fantasma Desactivada"; break;
case 76: m_player1->setColor({255, 60, 0}); msg = "Fuego en el Icono"; break;
case 77: m_player1->setColor({0, 240, 255}); msg = "Hielo en el Icono"; break;
case 78: m_player1->setColor({0, 0, 0}); msg = "Modo Sombra"; break;
case 79: m_player1->setColor({255, 215, 0}); msg = "Modo Oro"; break;
case 80: m_player1->setColor({255, 255, 255}); msg = "Color Original"; break;
case 81: this->setRotation(180.0f); this->setScaleX(-1.0f); msg = "Pantalla Invertida + Espejo"; break;
case 82: m_player1->toggleDartMode(true, true); m_player1->togglePlayerScale(true, true); CCDirector::get()->getScheduler()->setTimeScale(1.5f); msg = "Combo Hardcore: Mini Wave 1.5x"; break;
case 83: m_player1->toggleFlyMode(true, true); m_player1->setScale(1.8f); m_player1->flipGravity(true, true); msg = "Nave Gigante Invertida"; break;
case 84: m_player1->toggleRobotMode(true, true); m_player1->m_gravityMod = 0.45f; msg = "Robot Lunar"; break;
case 85: this->toggleDualMode(nullptr, true, m_player1, true); m_fields->m_drunkCam = true; msg = "Dual + Camara Borracha"; break;
case 86: this->setRotation(25.0f); msg = "Pantalla Inclinada 25"; break;
case 87: this->setRotation(-25.0f); msg = "Pantalla Inclinada -25"; break;
case 88: this->setRotation(45.0f); msg = "Jugando en Diagonal (45)"; break;
case 89: this->setSkewX(15.0f); this->setSkewY(15.0f); msg = "Deformacion Rombo"; break;
case 90: this->setSkewY(-18.0f); msg = "Pantalla Chueca"; break;
case 91: this->shakeCamera(1.0f, 12.0f, 0.0f); msg = "Mini Terremoto"; break;
case 92: this->shakeCamera(3.0f, 18.0f, 0.0f); msg = "Mega Terremoto"; break;
case 93: m_fields->m_overrideInterval = 6.0f; msg = "Frenesi: Siguiente en 6s"; break;
case 94: m_fields->m_overrideInterval = 5.0f; msg = "Modo Metralleta: Siguiente en 5s"; break;
case 95: m_fields->m_overrideInterval = 25.0f; msg = "Respiro de 25 Segundos"; break;
case 96: CCDirector::get()->getScheduler()->setTimeScale(0.05f); msg = "Micro-Lag Falso"; break;
case 97: CCDirector::get()->getScheduler()->setTimeScale(1.8f); msg = "Aceleron Subito (1.8x)"; break;
case 98: m_player1->setScaleX(-1.0f); msg = "Icono Mirando Hacia Atras"; break;
case 99: m_player1->setScaleY(-1.0f); msg = "Icono Boca Abajo"; break;
case 100: m_player1->setScaleX(1.0f); m_player1->setScaleY(1.0f); m_player1->setScale(1.0f); msg = "Forma del Icono Restaurada"; break;
case 101: m_fields->m_drunkCam = false; m_fields->m_spin360 = false; this->setRotation(0.0f); this->setSkewX(0.0f); this->setSkewY(0.0f); msg = "Camara Enderezada"; break;
case 102: m_fields->m_dvdMode = false; this->setPosition({0.0f, 0.0f}); msg = "Camara Centrada"; break;
case 103: ChaosState::resetAll(); msg = "Controles Restaurados"; break;
case 104: m_fields->m_jellyScreen = false; m_fields->m_breathZoom = false; this->setScale(1.0f); msg = "Purificacion Visual"; break;
case 105: cleanAllEffects(); msg = "LIMPIEZA TOTAL"; break;
}
m_fields->m_lastEffectText = msg;
m_fields->m_activeEffectTimer = 5.0f;
}
};
