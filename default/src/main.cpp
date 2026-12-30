#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <string>

using namespace geode::prelude;

namespace ChaosState {
    bool randomVehicleOnJump = false;
    bool shakeOnJump = false;

    void resetAll() {
        randomVehicleOnJump = false;
        shakeOnJump = false;
    }
}

class $modify(ChaosPlayer, PlayerObject) {
    void pushButton(PlayerButton btn) {
        PlayerObject::pushButton(btn);
        if (btn != PlayerButton::Jump) return;

        if (ChaosState::randomVehicleOnJump) {
            int v = (std::rand() % 7) + 1;
            if (v == 1) this->toggleFlyMode(true, true);
            else if (v == 2) this->toggleRollMode(true, true);
            else if (v == 3) this->toggleBirdMode(true, true);
            else if (v == 4) this->toggleDartMode(true, true);
            else if (v == 5) this->toggleRobotMode(true, true);
            else if (v == 6) this->toggleSpiderMode(true, true);
            else this->toggleSwingMode(true, true);
        }
        if (ChaosState::shakeOnJump) {
            if (auto pl = PlayLayer::get()) pl->shakeCamera(0.3f, 12.0f, 0.0f);
        }
    }
};

class $modify(MegaChaosPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* m_hudLabel = nullptr;
        CCLayerColor* m_flashOverlay = nullptr;
        CCLayerColor* m_bsodLayer = nullptr;
        CCLayerColor* m_dvdBox = nullptr;
        ccColor3B m_savedColor = {255, 255, 255};
        bool m_hasSavedColor = false;

        std::string m_lastEffectText = "";
        float m_activeEffectTimer = 0.0f;
        float m_timer = 0.0f;
        float m_effectClock = 0.0f;
        float m_subTimer = 0.0f;

        bool m_fps15Mode = false;
        float m_fpsAccum = 0.0f;
        bool m_spinVehicle = false;
        bool m_drunkCam = false;
        bool m_spinScreen = false;
        bool m_permaShake = false;
        bool m_blinkIcon = false;
        bool m_flashbang = false;
        float m_flashAlpha = 0.0f;
        bool m_nineZones = false;
        bool m_rainbowIcon = false;
        bool m_dvdMode = false;
        float m_dvdX = 120.0f;
        float m_dvdY = 120.0f;
        float m_dvdVX = 210.0f;
        float m_dvdVY = 165.0f;
        bool m_jellyScreen = false;
        bool m_breathZoom = false;
        bool m_pancakeIcon = false;
        bool m_noodleIcon = false;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        std::srand((unsigned int)std::time(nullptr));
        auto winSize = CCDirector::get()->getWinSize();

        m_fields->m_flashOverlay = CCLayerColor::create({255, 255, 255, 0});
        m_fields->m_flashOverlay->setZOrder(996);
        this->addChild(m_fields->m_flashOverlay);

        m_fields->m_bsodLayer = CCLayerColor::create({0, 102, 204, 245});
        auto sadFace = CCLabelBMFont::create(":(", "bigFont.fnt");
        sadFace->setPosition({95.0f, winSize.height - 65.0f});
        sadFace->setScale(1.4f);
        m_fields->m_bsodLayer->addChild(sadFace);

        auto bsodTitle = CCLabelBMFont::create("Tu PC tuvo un problema y necesita reiniciarse.", "goldFont.fnt");
        bsodTitle->setPosition({winSize.width / 2.0f, winSize.height / 2.0f + 15.0f});
        bsodTitle->setScale(0.62f);
        m_fields->m_bsodLayer->addChild(bsodTitle);

        auto bsodSub = CCLabelBMFont::create("Codigo de detencion: GEOMETRY_DASH_CHAOS_CRASH", "chatFont.fnt");
        bsodSub->setPosition({winSize.width / 2.0f, winSize.height / 2.0f - 25.0f});
        bsodSub->setScale(0.85f);
        m_fields->m_bsodLayer->addChild(bsodSub);

        m_fields->m_bsodLayer->setVisible(false);
        m_fields->m_bsodLayer->setZOrder(997);
        this->addChild(m_fields->m_bsodLayer);

        m_fields->m_dvdBox = CCLayerColor::create({255, 0, 120, 235}, 125.0f, 65.0f);
        auto dvdText = CCLabelBMFont::create("DVD", "bigFont.fnt");
        dvdText->setPosition({62.5f, 32.5f});
        dvdText->setScale(0.75f);
        m_fields->m_dvdBox->addChild(dvdText);
        m_fields->m_dvdBox->setVisible(false);
        m_fields->m_dvdBox->setZOrder(998);
        this->addChild(m_fields->m_dvdBox);

        m_fields->m_hudLabel = CCLabelBMFont::create("Chaos GD Activo", "bigFont.fnt");
        m_fields->m_hudLabel->setPosition({winSize.width / 2.0f, winSize.height - 28.0f});
        m_fields->m_hudLabel->setScale(0.42f);
        m_fields->m_hudLabel->setZOrder(999);
        this->addChild(m_fields->m_hudLabel);

        if (m_player1) {
            m_fields->m_savedColor = m_player1->getColor();
            m_fields->m_hasSavedColor = true;
        }

        return true;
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
        m_fields->m_timer = 0.0f;
        m_fields->m_fps15Mode = false;
        m_fields->m_fpsAccum = 0.0f;
        m_fields->m_spinVehicle = false;
        m_fields->m_drunkCam = false;
        m_fields->m_spinScreen = false;
        m_fields->m_permaShake = false;
        m_fields->m_blinkIcon = false;
        m_fields->m_flashbang = false;
        m_fields->m_flashAlpha = 0.0f;
        m_fields->m_nineZones = false;
        m_fields->m_rainbowIcon = false;
        m_fields->m_dvdMode = false;
        m_fields->m_jellyScreen = false;
        m_fields->m_breathZoom = false;
        m_fields->m_pancakeIcon = false;
        m_fields->m_noodleIcon = false;

        this->setRotation(0.0f);
        this->setScale(1.0f);
        this->setScaleX(1.0f);
        this->setScaleY(1.0f);
        this->setSkewX(0.0f);
        this->setSkewY(0.0f);
        this->setPosition({0.0f, 0.0f});
        CCDirector::get()->getScheduler()->setTimeScale(1.0f);
        FMODAudioEngine::sharedEngine()->resumeAllMusic();

        if (m_fields->m_flashOverlay) {
            m_fields->m_flashOverlay->setColor({255, 255, 255});
            m_fields->m_flashOverlay->setOpacity(0);
        }

        if (m_fields->m_bsodLayer) {
            m_fields->m_bsodLayer->setVisible(false);
        }

        if (m_fields->m_dvdBox) {
            m_fields->m_dvdBox->setVisible(false);
        }

        if (m_player1) {
            m_player1->setVisible(true);
            m_player1->setOpacity(255);
            if (m_fields->m_hasSavedColor) {
                m_player1->setColor(m_fields->m_savedColor);
            }
            m_player1->setScale(1.0f);
            m_player1->setScaleX(1.0f);
            m_player1->setScaleY(1.0f);
            m_player1->setRotation(0.0f);
            if (m_player1->m_iconSprite) {
                m_player1->m_iconSprite->setRotation(0.0f);
            }
            m_player1->m_gravityMod = 1.0f;
            m_player1->togglePlatformerMode(false);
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

        if (!m_fields->m_hasSavedColor) {
            m_fields->m_savedColor = m_player1->getColor();
            m_fields->m_hasSavedColor = true;
        }

        float ts = CCDirector::get()->getScheduler()->getTimeScale();
        float realDt = (ts > 0.001f) ? (dt / ts) : dt;

        m_fields->m_effectClock += realDt;
        m_fields->m_subTimer += realDt;

        if (m_fields->m_activeEffectTimer > 0.0f) {
            m_fields->m_activeEffectTimer -= realDt;
            if (m_fields->m_activeEffectTimer <= 0.0f) {
                cleanAllEffects();
            }
        }

        if (m_fields->m_fps15Mode) {
            m_fields->m_fpsAccum += realDt;
            if (m_fields->m_fpsAccum >= (1.0f / 15.0f)) {
                m_fields->m_fpsAccum = 0.0f;
                CCDirector::get()->getScheduler()->setTimeScale(1.0f);
                FMODAudioEngine::sharedEngine()->resumeAllMusic();
            } else {
                CCDirector::get()->getScheduler()->setTimeScale(0.01f);
                FMODAudioEngine::sharedEngine()->pauseAllMusic(true);
            }
        }

        if (m_fields->m_spinVehicle && m_player1->m_iconSprite) {
            m_player1->m_iconSprite->setRotation(m_player1->m_iconSprite->getRotation() + 720.0f * realDt);
        }

        if (m_fields->m_pancakeIcon) {
            m_player1->setScaleX(1.85f);
            m_player1->setScaleY(0.38f);
        }

        if (m_fields->m_noodleIcon) {
            m_player1->setScaleX(0.38f);
            m_player1->setScaleY(1.95f);
        }

        if (m_fields->m_flashbang && m_fields->m_flashOverlay) {
            m_fields->m_flashAlpha -= 35.0f * realDt;
            if (m_fields->m_flashAlpha < 0.0f) m_fields->m_flashAlpha = 0.0f;
            m_fields->m_flashOverlay->setOpacity((GLubyte)m_fields->m_flashAlpha);
        }

        if (m_fields->m_nineZones) {
            int cell = ((int)(m_fields->m_effectClock * 5.0f)) % 9;
            float gx = (cell % 3 - 1) * 90.0f;
            float gy = (cell / 3 - 1) * 55.0f;
            this->setScale(1.55f);
            this->setPosition({gx, gy});
        }

        if (m_fields->m_dvdMode && m_fields->m_dvdBox) {
            auto winSize = CCDirector::get()->getWinSize();
            m_fields->m_dvdBox->setVisible(true);
            m_fields->m_dvdX += m_fields->m_dvdVX * realDt;
            m_fields->m_dvdY += m_fields->m_dvdVY * realDt;
            bool bounced = false;
            if (m_fields->m_dvdX > winSize.width - 125.0f) { m_fields->m_dvdX = winSize.width - 125.0f; m_fields->m_dvdVX *= -1.0f; bounced = true; }
            if (m_fields->m_dvdX < 0.0f) { m_fields->m_dvdX = 0.0f; m_fields->m_dvdVX *= -1.0f; bounced = true; }
            if (m_fields->m_dvdY > winSize.height - 65.0f) { m_fields->m_dvdY = winSize.height - 65.0f; m_fields->m_dvdVY *= -1.0f; bounced = true; }
            if (m_fields->m_dvdY < 0.0f) { m_fields->m_dvdY = 0.0f; m_fields->m_dvdVY *= -1.0f; bounced = true; }
            if (bounced) {
                GLubyte r = (GLubyte)((std::rand() % 215) + 40);
                GLubyte g = (GLubyte)((std::rand() % 215) + 40);
                GLubyte b = (GLubyte)((std::rand() % 215) + 40);
                m_fields->m_dvdBox->setColor({r, g, b});
            }
            m_fields->m_dvdBox->setPosition({m_fields->m_dvdX, m_fields->m_dvdY});
        }

        if (m_fields->m_jellyScreen) {
            this->setScaleX(1.25f + std::sin(m_fields->m_effectClock * 5.0f) * 0.20f);
            this->setScaleY(1.25f + std::cos(m_fields->m_effectClock * 5.0f) * 0.20f);
        }

        if (m_fields->m_breathZoom) {
            this->setScale(1.35f + std::sin(m_fields->m_effectClock * 2.5f) * 0.30f);
        }

        if (m_fields->m_rainbowIcon) {
            GLubyte r = (GLubyte)((std::sin(m_fields->m_effectClock * 6.0f) + 1.0f) * 127);
            GLubyte g = (GLubyte)((std::sin(m_fields->m_effectClock * 6.0f + 2.0f) + 1.0f) * 127);
            GLubyte b = (GLubyte)((std::sin(m_fields->m_effectClock * 6.0f + 4.0f) + 1.0f) * 127);
            m_player1->setColor({r, g, b});
        }

        if (m_fields->m_drunkCam) {
            this->setScale(1.22f);
            this->setRotation(std::sin(m_fields->m_effectClock * 3.5f) * 14.0f);
        }

        if (m_fields->m_spinScreen) {
            this->setScale(1.35f);
            this->setRotation(this->getRotation() + 72.0f * realDt);
        }

        if (m_fields->m_permaShake) {
            this->shakeCamera(0.15f, 8.0f, 0.0f);
        }

        if (m_fields->m_subTimer >= 0.5f) {
            m_fields->m_subTimer = 0.0f;
            if (m_fields->m_blinkIcon) m_player1->setVisible(!m_player1->isVisible());
        }

        float cd = (float)Mod::get()->getSettingValue<double>("cooldown");
        m_fields->m_timer += realDt;

        if (m_fields->m_activeEffectTimer > 0.0f && m_fields->m_hudLabel) {
            int activeRem = (int)std::ceil(m_fields->m_activeEffectTimer);
            if (activeRem < 1) activeRem = 1;
            m_fields->m_hudLabel->setColor({255, 220, 0});
            m_fields->m_hudLabel->setScale(0.48f);
            std::string activeStr = m_fields->m_lastEffectText + " (" + std::to_string(activeRem) + "s)";
            m_fields->m_hudLabel->setString(activeStr.c_str());
        } else if (m_fields->m_hudLabel) {
            int rem = (int)std::ceil(cd - m_fields->m_timer);
            if (rem < 0) rem = 0;
            m_fields->m_hudLabel->setColor({255, 255, 255});
            m_fields->m_hudLabel->setScale(0.38f);
            std::string countStr = "Proximo caos en: " + std::to_string(rem) + "s";
            m_fields->m_hudLabel->setString(countStr.c_str());
        }

        if (m_fields->m_timer >= cd) {
            m_fields->m_timer = 0.0f;
            triggerShapiroEffect();
        }
    }

    void triggerShapiroEffect() {
        cleanAllEffects();

        int id = (std::rand() % 40) + 1;
        std::string msg = "Efecto #" + std::to_string(id);

        switch (id) {
            case 1: m_fields->m_fps15Mode = true; msg = "Jugar a 15 FPS"; break;
            case 2: this->setScaleX(-1.0f); msg = "Portal Espejo"; break;
            case 3: m_player1->setVisible(false); msg = "Icono Invisible"; break;
            case 4: ChaosState::randomVehicleOnJump = true; msg = "Vehiculo Aleatorio al Saltar"; break;
            case 5: m_fields->m_spinVehicle = true; msg = "Giro del Vehiculo"; break;
            case 6: CCDirector::get()->getScheduler()->setTimeScale(1.65f); msg = "Speedhack 1.65x"; break;
            case 7: CCDirector::get()->getScheduler()->setTimeScale(0.55f); msg = "Camara Lenta 0.55x"; break;
            case 8: this->pauseGame(false); msg = "Pausa del Juego"; break;
            case 9: m_player1->togglePlatformerMode(true); msg = "Modo Plataforma"; break;
            case 10:
                m_fields->m_flashbang = true;
                m_fields->m_flashAlpha = 255.0f;
                if (m_fields->m_flashOverlay) { m_fields->m_flashOverlay->setColor({255, 255, 255}); m_fields->m_flashOverlay->setOpacity(255); }
                FMODAudioEngine::sharedEngine()->playEffect("explode_11.ogg");
                msg = "Flashbang"; break;
            case 11:
                if (m_fields->m_flashOverlay) { m_fields->m_flashOverlay->setColor({200, 0, 0}); m_fields->m_flashOverlay->setOpacity(180); }
                FMODAudioEngine::sharedEngine()->playEffect("explode_11.ogg");
                this->shakeCamera(1.5f, 20.0f, 0.0f);
                msg = "Screamer"; break;
            case 12: m_fields->m_nineZones = true; msg = "Camara 9 Zonas"; break;
            case 13:
                if (m_fields->m_bsodLayer) m_fields->m_bsodLayer->setVisible(true);
                msg = "Pantallazo Azul (BSOD)"; break;
            case 14: m_fields->m_dvdMode = true; msg = "Logo DVD Rebotando"; break;
            case 15:
                if (m_fields->m_flashOverlay) { m_fields->m_flashOverlay->setColor({40, 175, 40}); m_fields->m_flashOverlay->setOpacity(115); }
                m_player1->setColor({155, 188, 15});
                msg = "Filtro Game Boy"; break;
            case 16: this->setRotation(180.0f); msg = "Pantalla de Cabeza (180)"; break;
            case 17: this->setScaleY(-1.0f); msg = "Espejo Vertical"; break;
            case 18: m_fields->m_drunkCam = true; msg = "Camara Borracha"; break;
            case 19: m_fields->m_spinScreen = true; msg = "Pantalla Giratoria 360"; break;
            case 20: m_fields->m_permaShake = true; msg = "Terremoto"; break;
            case 21: this->setScale(2.2f); msg = "Zoom Extremo"; break;
            case 22: this->setScale(1.6f); msg = "Zoom Cercano"; break;
            case 23: this->setScaleX(1.6f); this->setScaleY(1.0f); msg = "Pantalla Gordita"; break;
            case 24: this->setScaleX(1.0f); this->setScaleY(1.6f); msg = "Pantalla Estirada"; break;
            case 25:
                if (m_fields->m_flashOverlay) { m_fields->m_flashOverlay->setColor({0, 0, 0}); m_fields->m_flashOverlay->setOpacity(235); }
                msg = "Apagon Total"; break;
            case 26: m_fields->m_blinkIcon = true; msg = "Icono Parpadeante"; break;
            case 27: m_player1->setScale(2.4f); msg = "Icono Gigante"; break;
            case 28: m_player1->togglePlayerScale(true, true); msg = "Modo Mini"; break;
            case 29: m_player1->flipGravity(!m_player1->m_isUpsideDown, true); msg = "Gravedad Invertida"; break;
            case 30: m_fields->m_rainbowIcon = true; msg = "Disco 80s Arcoiris"; break;
            case 31: m_player1->m_gravityMod = 0.45f; msg = "Gravedad Lunar"; break;
case 32: m_player1->m_gravityMod = 1.9f; msg = "Gravedad Pesada"; break;
case 33: m_fields->m_breathZoom = true; msg = "Zoom Respiracion"; break;
case 34: m_fields->m_jellyScreen = true; msg = "Efecto Gelatina"; break;
case 35: m_player1->toggleDartMode(true, true); msg = "Wave Forzado"; break;
case 36: this->setScale(1.35f); this->setSkewX(18.0f); msg = "Perspectiva Star Wars"; break;
case 37: m_fields->m_pancakeIcon = true; msg = "Icono Panqueque"; break;
case 38: m_fields->m_noodleIcon = true; msg = "Icono Fideo"; break;
case 39: ChaosState::shakeOnJump = true; msg = "Terremoto al Saltar"; break;
case 40: this->destroyPlayer(m_player1, nullptr); msg = "Muerte Automatica (Auto-Kill)"; break;
}
m_fields->m_lastEffectText = msg;
m_fields->m_activeEffectTimer = 8.0f;
}
};
