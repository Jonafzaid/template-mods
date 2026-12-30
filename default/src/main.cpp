#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <string>
#include <vector>

using namespace geode::prelude;

namespace ChaosState {
    bool randomVehicleOnJump = false;
    bool shakeOnJump = false;
    float jumpShakeTimer = 0.0f;
    bool deathScreenVisible = false;
    float deathGraceTimer = 0.0f;

    void resetAll() {
        randomVehicleOnJump = false;
        shakeOnJump = false;
        jumpShakeTimer = 0.0f;
    }
}

class $modify(ChaosPlayer, PlayerObject) {
    void pushButton(PlayerButton btn) {
        if (ChaosState::deathScreenVisible) {
#ifdef GEODE_IS_ANDROID
            if (ChaosState::deathGraceTimer <= 0.0f) {
                if (auto pl = PlayLayer::get()) {
                    ChaosState::deathScreenVisible = false;
                    pl->resetLevel();
                }
            }
#endif
            return;
        }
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
            ChaosState::jumpShakeTimer = 0.35f;
        }
    }
};

class $modify(ChaosKeyboard, CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat, double timestamp) {
        if (down && !repeat && ChaosState::deathScreenVisible) {
            if (key == enumKeyCodes::KEY_Enter) {
                if (auto pl = PlayLayer::get()) {
                    ChaosState::deathScreenVisible = false;
                    pl->resetLevel();
                    return true;
                }
            }
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, repeat, timestamp);
    }
};

class $modify(MegaChaosPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* m_hudLabel = nullptr;
        CCLayerColor* m_flashOverlay = nullptr;
        CCLayerColor* m_bsodLayer = nullptr;
        CCLayerColor* m_dvdBox = nullptr;
        CCLayerColor* m_deathOverlay = nullptr;
        CCLabelBMFont* m_deathCauseLabel = nullptr;
        CCLabelBMFont* m_deathTipLabel = nullptr;
        CCSprite* m_palaSprite = nullptr;
        CCRenderTexture* m_renderTex = nullptr;
        CCNode* m_nineGridNode = nullptr;
        bool m_isRenderingGrid = false;

        ccColor3B m_savedColor = {255, 255, 255};
        bool m_hasSavedColor = false;
        float m_savedMusicVol = 1.0f;
        float m_savedSfxVol = 1.0f;
        bool m_audioBoosted = false;

        int m_activeEffectId = 0;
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
        bool m_nineScreens = false;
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
        bool m_giantIcon = false;
        bool m_earrapeMode = false;
        float m_screamerTimer = 0.0f;
    };

    std::string getAdviceForEffect(int id) {
        switch (id) {
            case 1: return "Consejo: Anticipa tus saltos medio segundo antes por el lag.";
            case 2: return "Consejo: Ignora la direccion visual y lee los obstaculos al reves.";
            case 3: return "Consejo: Guiate por la estela del suelo o el centro de la camara.";
            case 4: return "Consejo: Haz los menos clics posibles para no cambiar de vehiculo.";
            case 5: return "Consejo: El hitbox no gira, solo el dibujo; manten la calma.";
            case 6: return "Consejo: Reacciona mas rapido y haz toques cortos en nave.";
            case 7: return "Consejo: Aprovecha la camara lenta para medir cada salto al milimetro.";
            case 8: return "Consejo: Ten el dedo listo para reanudar y mantener el ritmo.";
            case 9: return "Consejo: En modo plataforma tienes que mantener presionado para avanzar.";
            case 10: return "Consejo: Memoriza los siguientes 2 segundos del nivel antes de quedar ciego.";
            case 11: return "Consejo: Que no te asuste la pala; sigue el ritmo de la musica.";
            case 12: return "Consejo: Enfoca la vista unicamente en el cuadro del centro.";
            case 13: return "Consejo: Es falso! Sigue saltando de memoria hasta que se quite.";
            case 14: return "Consejo: No te distraigas mirando si el cuadro DVD pega en la esquina.";
            case 15: return "Consejo: El filtro verde no cambia fisicas, juega normal.";
            case 16: return "Consejo: Voltea tu mente (o tu cabeza) 180 grados.";
            case 17: return "Consejo: Ahora el techo es tu suelo; lee de arriba hacia abajo.";
            case 18: return "Consejo: Fija la mirada en tu icono y no en los bordes que se mueven.";
            case 19: return "Consejo: Usa el centro de la pantalla como eje y no pierdas el ritmo.";
            case 20: return "Consejo: Ignora el temblor de camara, las plataformas siguen quietas.";
            case 21: return "Consejo: Con tanto zoom tendras menos tiempo de reaccion; salta rapido.";
            case 22: return "Consejo: Aprovecha el zoom cercano para ver mejor los pinchos.";
            case 23: return "Consejo: Aunque se vea ancho, las distancias de salto son las mismas.";
            case 24: return "Consejo: Aunque se vea estirado, tu hitbox no cambio.";
            case 25: return "Consejo: Guiate por los brillos y el ritmo de la cancion.";
            case 26: return "Consejo: Calcula tu posicion entre cada parpadeo del icono.";
            case 27: return "Consejo: Tu hitbox sigue siendo normal aunque te veas gigante.";
            case 28: return "Consejo: Recuerda que en mini saltas menos alto pero caes mas rapido.";
            case 29: return "Consejo: Preparate para saltar hacia abajo apenas cambie la gravedad.";
            case 30: return "Consejo: Que los colores disco no te hipnoticen; mira los pinchos.";
            case 31: return "Consejo: Salta mucho antes porque flotaras el doble en el aire.";
            case 32: return "Consejo: Con gravedad pesada caeras muy rapido; salta al borde.";
            case 33: return "Consejo: No te marees con el zoom y manten el timing.";
            case 34: return "Consejo: Ignora la deformacion de gelatina y sigue la musica.";
            case 35: return "Consejo: Haz zig-zag corto para sobrevivir con el Wave forzado.";
            case 36: return "Consejo: Calcula la inclinacion antes de saltar sobre pinchos.";
            case 37: return "Consejo: Te ves aplastado pero tu altura de salto sigue igual.";
            case 38: return "Consejo: Te ves flaco pero tu ancho de colision no cambio.";
            case 39: return "Consejo: Haz clics limpios y no entres en panico por la sacudida.";
            case 40: return "Consejo: Este era muerte segura... F en el chat.";
            case 41: return "Consejo: Baja un poco el volumen si te satura los oidos!";
            default: return "Consejo: Esquiva los pinchos y manten la concentracion!";
        }
    }
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        std::srand((unsigned int)std::time(nullptr));
        auto winSize = CCDirector::get()->getWinSize();

        m_fields->m_renderTex = CCRenderTexture::create((int)winSize.width, (int)winSize.height);
        m_fields->m_renderTex->retain();

        m_fields->m_nineGridNode = CCNode::create();
        m_fields->m_nineGridNode->setZOrder(990);
        m_fields->m_nineGridNode->setVisible(false);
        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                auto spr = CCSprite::createWithTexture(m_fields->m_renderTex->getSprite()->getTexture());
                spr->setFlipY(true);
                spr->setScale(1.0f / 3.0f);
                spr->setPosition({
                    (col + 0.5f) * (winSize.width / 3.0f),
                    (row + 0.5f) * (winSize.height / 3.0f)
                });
                m_fields->m_nineGridNode->addChild(spr);
            }
        }
        this->addChild(m_fields->m_nineGridNode);

        m_fields->m_flashOverlay = CCLayerColor::create({255, 255, 255, 0});
        m_fields->m_flashOverlay->setZOrder(995);
        this->addChild(m_fields->m_flashOverlay);

        std::string palaPath = (Mod::get()->getResourcesDir() / "pala.png").generic_string();
        auto img = new CCImage();
        if (img->initWithImageFile(palaPath.c_str())) {
            auto tex = new CCTexture2D();
            tex->initWithImage(img);
            m_fields->m_palaSprite = CCSprite::createWithTexture(tex);
            tex->release();
        }
        img->release();

        if (!m_fields->m_palaSprite) {
            m_fields->m_palaSprite = CCSprite::createWithSpriteFrameName("GJ_deleteIcon_001.png");
        }
        if (m_fields->m_palaSprite) {
            m_fields->m_palaSprite->setPosition({winSize.width / 2.0f, winSize.height / 2.0f});
            float scaleX = (winSize.width * 0.78f) / m_fields->m_palaSprite->getContentSize().width;
            float scaleY = (winSize.height * 0.88f) / m_fields->m_palaSprite->getContentSize().height;
            m_fields->m_palaSprite->setScale(std::min(scaleX, scaleY));
            m_fields->m_palaSprite->setVisible(false);
            m_fields->m_palaSprite->setZOrder(996);
            this->addChild(m_fields->m_palaSprite);
        }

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

        m_fields->m_deathOverlay = CCLayerColor::create({15, 15, 25, 225});
        auto deathTitle = CCLabelBMFont::create("HAS MUERTO!", "bigFont.fnt");
        deathTitle->setPosition({winSize.width / 2.0f, winSize.height / 2.0f + 65.0f});
        deathTitle->setColor({255, 70, 70});
        deathTitle->setScale(0.75f);
        m_fields->m_deathOverlay->addChild(deathTitle);

        m_fields->m_deathCauseLabel = CCLabelBMFont::create("Moriste sin efectos activos", "goldFont.fnt");
        m_fields->m_deathCauseLabel->setPosition({winSize.width / 2.0f, winSize.height / 2.0f + 20.0f});
        m_fields->m_deathCauseLabel->setScale(0.55f);
        m_fields->m_deathOverlay->addChild(m_fields->m_deathCauseLabel);

        m_fields->m_deathTipLabel = CCLabelBMFont::create("Consejo: Esquiva los pinchos!", "chatFont.fnt");
        m_fields->m_deathTipLabel->setPosition({winSize.width / 2.0f, winSize.height / 2.0f - 18.0f});
        m_fields->m_deathTipLabel->setScale(0.95f);
        m_fields->m_deathOverlay->addChild(m_fields->m_deathTipLabel);

        auto retryLabel = CCLabelBMFont::create("Presiona ENTER para volver a intentar", "bigFont.fnt");
        retryLabel->setPosition({winSize.width / 2.0f, winSize.height / 2.0f - 65.0f});
        retryLabel->setColor({100, 255, 130});
        retryLabel->setScale(0.42f);
        m_fields->m_deathOverlay->addChild(retryLabel);

        m_fields->m_deathOverlay->setVisible(false);
        m_fields->m_deathOverlay->setZOrder(1000);
        this->addChild(m_fields->m_deathOverlay);

        if (m_player1) {
            m_fields->m_savedColor = m_player1->getColor();
            m_fields->m_hasSavedColor = true;
        }

        return true;
    }

    void destroyPlayer(PlayerObject* player, GameObject* obj) {
        bool wasDead = m_player1 ? m_player1->m_isDead : false;
        PlayLayer::destroyPlayer(player, obj);

        if (!wasDead && player == m_player1 && m_player1->m_isDead
            && Mod::get()->getSettingValue<bool>("enabled")
            && Mod::get()->getSettingValue<bool>("death-screen")) {
            std::string causeStr = (m_fields->m_activeEffectTimer > 0.0f && m_fields->m_activeEffectId > 0)
                ? ("Moriste bajo el efecto: " + m_fields->m_lastEffectText)
                : "Moriste sin ningun efecto activo (Skill Issue)";
            std::string tipStr = getAdviceForEffect(m_fields->m_activeEffectId);

            if (m_fields->m_deathCauseLabel) m_fields->m_deathCauseLabel->setString(causeStr.c_str());
            if (m_fields->m_deathTipLabel) m_fields->m_deathTipLabel->setString(tipStr.c_str());
            if (m_fields->m_deathOverlay) m_fields->m_deathOverlay->setVisible(true);
            ChaosState::deathScreenVisible = true;
            ChaosState::deathGraceTimer = 0.6f;
        }
    }

    void resetLevel() {
        if (ChaosState::deathScreenVisible) {
            return;
        }
        if (m_fields->m_deathOverlay) m_fields->m_deathOverlay->setVisible(false);
        PlayLayer::resetLevel();
        if (Mod::get()->getSettingValue<bool>("reset-on-death")) {
            cleanAllEffects();
        }
    }

    void onQuit() {
        ChaosState::deathScreenVisible = false;
        cleanAllEffects();
        if (m_fields->m_renderTex) {
            m_fields->m_renderTex->release();
            m_fields->m_renderTex = nullptr;
        }
        PlayLayer::onQuit();
    }
    void restoreAudioIfBoosted() {
        if (m_fields->m_audioBoosted) {
            FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(m_fields->m_savedMusicVol);
            FMODAudioEngine::sharedEngine()->setEffectsVolume(m_fields->m_savedSfxVol);
            m_fields->m_audioBoosted = false;
        }
    }

    void cleanAllEffects() {
        ChaosState::resetAll();
        m_fields->m_activeEffectId = 0;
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
        m_fields->m_nineScreens = false;
        m_fields->m_rainbowIcon = false;
        m_fields->m_dvdMode = false;
        m_fields->m_jellyScreen = false;
        m_fields->m_breathZoom = false;
        m_fields->m_pancakeIcon = false;
        m_fields->m_noodleIcon = false;
        m_fields->m_giantIcon = false;
        m_fields->m_earrapeMode = false;
        m_fields->m_screamerTimer = 0.0f;

        this->setRotation(0.0f);
        this->setScale(1.0f);
        this->setScaleX(1.0f);
        this->setScaleY(1.0f);
        this->setSkewX(0.0f);
        this->setSkewY(0.0f);
        this->setPosition({0.0f, 0.0f});
        CCDirector::get()->getScheduler()->setTimeScale(1.0f);
        FMODAudioEngine::sharedEngine()->resumeAllMusic();
        restoreAudioIfBoosted();

        if (m_fields->m_nineGridNode) m_fields->m_nineGridNode->setVisible(false);
        if (m_fields->m_palaSprite) m_fields->m_palaSprite->setVisible(false);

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
        if (m_fields->m_isRenderingGrid) return;
        if (!Mod::get()->getSettingValue<bool>("enabled")) {
            if (m_fields->m_hudLabel) m_fields->m_hudLabel->setVisible(false);
            return;
        }
        if (m_fields->m_hudLabel) m_fields->m_hudLabel->setVisible(true);

        float ts = CCDirector::get()->getScheduler()->getTimeScale();
        float realDt = (ts > 0.001f) ? (dt / ts) : dt;

        if (ChaosState::deathGraceTimer > 0.0f) {
            ChaosState::deathGraceTimer -= realDt;
        }

        if (m_isPaused || !m_player1 || m_player1->m_isDead) return;

        if (!m_fields->m_hasSavedColor) {
            m_fields->m_savedColor = m_player1->getColor();
            m_fields->m_hasSavedColor = true;
        }

        m_fields->m_effectClock += realDt;
        m_fields->m_subTimer += realDt;

        if (m_fields->m_activeEffectTimer > 0.0f) {
            m_fields->m_activeEffectTimer -= realDt;
            if (m_fields->m_activeEffectTimer <= 0.0f) {
                cleanAllEffects();
            }
        }

        if (ChaosState::jumpShakeTimer > 0.0f) {
            ChaosState::jumpShakeTimer -= realDt;
            float rx = (float)((std::rand() % 30) - 15);
            float ry = (float)((std::rand() % 30) - 15);
            float rr = (float)((std::rand() % 10) - 5);
            this->setScale(1.08f);
            this->setPosition({rx, ry});
            this->setRotation(rr);
            if (ChaosState::jumpShakeTimer <= 0.0f) {
                this->setScale(1.0f);
                this->setPosition({0.0f, 0.0f});
                this->setRotation(0.0f);
            }
        }

        if (m_fields->m_screamerTimer > 0.0f) {
            m_fields->m_screamerTimer -= realDt;
            float sx = (float)((std::rand() % 24) - 12);
            float sy = (float)((std::rand() % 24) - 12);
            auto winSize = CCDirector::get()->getWinSize();
            if (m_fields->m_palaSprite) {
                m_fields->m_palaSprite->setVisible(true);
                m_fields->m_palaSprite->setPosition({winSize.width / 2.0f + sx, winSize.height / 2.0f + sy});
            }
            if (m_fields->m_screamerTimer <= 0.0f) {
                if (m_fields->m_palaSprite) m_fields->m_palaSprite->setVisible(false);
                if (m_fields->m_flashOverlay) m_fields->m_flashOverlay->setOpacity(0);
                restoreAudioIfBoosted();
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

        if (m_fields->m_giantIcon) {
            m_player1->setScale(2.3f);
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
Usa el código con precaución.

Bloque 4 (pega esto justo debajo del Bloque 3 hasta el final)

cpp
        if (m_fields->m_nineScreens && m_fields->m_renderTex && m_fields->m_nineGridNode) {
            m_fields->m_isRenderingGrid = true;
            m_fields->m_nineGridNode->setVisible(false);
            if (m_fields->m_hudLabel) m_fields->m_hudLabel->setVisible(false);

            m_fields->m_renderTex->beginWithClear(0, 0, 0, 1);
            this->visit();
            m_fields->m_renderTex->end();

            if (m_fields->m_hudLabel) m_fields->m_hudLabel->setVisible(true);
            m_fields->m_nineGridNode->setVisible(true);
            m_fields->m_isRenderingGrid = false;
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

        if (m_fields->m_subTimer >= 0.4f) {
            m_fields->m_subTimer = 0.0f;
            if (m_fields->m_blinkIcon) m_player1->setVisible(!m_player1->isVisible());
            if (m_fields->m_earrapeMode) {
                FMODAudioEngine::sharedEngine()->playEffect("explode_11.ogg");
            }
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

        std::vector<int> enabledPool;
        for (int i = 1; i <= 41; i++) {
            std::string key = "eff-" + std::to_string(i);
            if (Mod::get()->getSettingValue<bool>(key)) {
                enabledPool.push_back(i);
            }
        }

        if (enabledPool.empty()) {
            m_fields->m_lastEffectText = "Activa al menos 1 efecto en ajustes";
            m_fields->m_activeEffectTimer = 3.0f;
            return;
        }

        int id = enabledPool[std::rand() % enabledPool.size()];
        m_fields->m_activeEffectId = id;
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
            case 11: {
                m_fields->m_screamerTimer = 2.5f;
                if (m_fields->m_flashOverlay) { m_fields->m_flashOverlay->setColor({180, 0, 0}); m_fields->m_flashOverlay->setOpacity(170); }
                if (!m_fields->m_audioBoosted) {
                    m_fields->m_savedMusicVol = FMODAudioEngine::sharedEngine()->getBackgroundMusicVolume();
                    m_fields->m_savedSfxVol = FMODAudioEngine::sharedEngine()->getEffectsVolume();
                    m_fields->m_audioBoosted = true;
                }
                FMODAudioEngine::sharedEngine()->setEffectsVolume(3.5f);
                std::string tuboPath = (Mod::get()->getResourcesDir() / "tubo.ogg").generic_string();
                for (int k = 0; k < 4; k++) {
                    FMODAudioEngine::sharedEngine()->playEffect(tuboPath.c_str());
                }
                msg = "Screamer (LA PALA + TUBO)"; break;
            }
            case 12: m_fields->m_nineScreens = true; msg = "9 Pantallas"; break;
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
            case 27: m_fields->m_giantIcon = true; msg = "Icono Gigante"; break;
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
case 41:
m_fields->m_earrapeMode = true;
if (!m_fields->m_audioBoosted) {
m_fields->m_savedMusicVol = FMODAudioEngine::sharedEngine()->getBackgroundMusicVolume();
m_fields->m_savedSfxVol = FMODAudioEngine::sharedEngine()->getEffectsVolume();
m_fields->m_audioBoosted = true;
}
FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(3.5f);
FMODAudioEngine::sharedEngine()->setEffectsVolume(3.5f);
msg = "Audio Saturado (Earrape)"; break;
}
m_fields->m_lastEffectText = msg;
m_fields->m_activeEffectTimer = 8.0f;
}
};
