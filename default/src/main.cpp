{
	"geode": "5.11.2",
	"gd": {
		"win": "2.2081",
		"android": "2.2081",
		"mac": "2.2081",
		"ios": "2.2081"
	},
	"id": "jonafzaid.mega-chaos-gd",
	"name": "Mega Chaos GD",
	"version": "v1.2.1",
	"developer": "Jonafzaid",
	"description": "40 efectos estilo Shapiroman + pantalla de muerte con consejos",
	"settings": {
		"enabled": {
			"type": "bool",
			"name": "Activar Mod",
			"description": "Enciende o apaga los efectos aleatorios",
			"default": true
		},
		"cooldown": {
			"type": "float",
			"name": "Tiempo entre efectos (segundos)",
			"description": "Cada cuantos segundos ocurre un efecto aleatorio",
			"default": 12.0,
			"min": 8.0,
			"max": 60.0,
			"control": {
				"slider": true,
				"slider-step": 1.0
			}
		},
		"reset-on-death": {
			"type": "bool",
			"name": "Limpiar efectos al morir",
			"description": "Si lo desactivas, los efectos siguen al reaparecer",
			"default": true
		},
		"death-screen": {
			"type": "bool",
			"name": "Pantalla de muerte con consejos",
			"description": "Muestra con que efecto moriste y como evitarlo (Enter para reintentar)",
			"default": true
		},
		"eff-1": { "type": "bool", "name": "1. Jugar a 15 FPS", "default": true },
		"eff-2": { "type": "bool", "name": "2. Portal Espejo", "default": true },
		"eff-3": { "type": "bool", "name": "3. Icono Invisible", "default": true },
		"eff-4": { "type": "bool", "name": "4. Vehiculo Aleatorio al Saltar", "default": true },
		"eff-5": { "type": "bool", "name": "5. Giro del Vehiculo", "default": true },
		"eff-6": { "type": "bool", "name": "6. Speedhack 1.65x", "default": true },
		"eff-7": { "type": "bool", "name": "7. Camara Lenta 0.55x", "default": true },
		"eff-8": { "type": "bool", "name": "8. Pausa del Juego", "default": true },
		"eff-9": { "type": "bool", "name": "9. Modo Plataforma", "default": true },
		"eff-10": { "type": "bool", "name": "10. Flashbang", "default": true },
		"eff-11": { "type": "bool", "name": "11. 9 Pantallas", "default": true },
		"eff-12": { "type": "bool", "name": "12. Pantallazo Azul (BSOD)", "default": true },
		"eff-13": { "type": "bool", "name": "13. Logo DVD Rebotando", "default": true },
		"eff-14": { "type": "bool", "name": "14. Filtro Game Boy", "default": true },
		"eff-15": { "type": "bool", "name": "15. Pantalla de Cabeza (180)", "default": true },
		"eff-16": { "type": "bool", "name": "16. Espejo Vertical", "default": true },
		"eff-17": { "type": "bool", "name": "17. Camara Borracha", "default": true },
		"eff-18": { "type": "bool", "name": "18. Pantalla Giratoria 360", "default": true },
		"eff-19": { "type": "bool", "name": "19. Terremoto", "default": true },
		"eff-20": { "type": "bool", "name": "20. Zoom Extremo", "default": true },
		"eff-21": { "type": "bool", "name": "21. Zoom Cercano", "default": true },
		"eff-22": { "type": "bool", "name": "22. Pantalla Gordita", "default": true },
		"eff-23": { "type": "bool", "name": "23. Pantalla Estirada", "default": true },
		"eff-24": { "type": "bool", "name": "24. Apagon Total", "default": true },
		"eff-25": { "type": "bool", "name": "25. Icono Parpadeante", "default": true },
		"eff-26": { "type": "bool", "name": "26. Icono Gigante", "default": true },
		"eff-27": { "type": "bool", "name": "27. Modo Mini", "default": true },
		"eff-28": { "type": "bool", "name": "28. Gravedad Invertida", "default": true },
		"eff-29": { "type": "bool", "name": "29. Disco 80s Arcoiris", "default": true },
		"eff-30": { "type": "bool", "name": "30. Gravedad Lunar", "default": true },
		"eff-31": { "type": "bool", "name": "31. Gravedad Pesada", "default": true },
		"eff-32": { "type": "bool", "name": "32. Zoom Respiracion", "default": true },
		"eff-33": { "type": "bool", "name": "33. Efecto Gelatina", "default": true },
		"eff-34": { "type": "bool", "name": "34. Wave Forzado", "default": true },
		"eff-35": { "type": "bool", "name": "35. Perspectiva Star Wars", "default": true },
		"eff-36": { "type": "bool", "name": "36. Icono Panqueque", "default": true },
		"eff-37": { "type": "bool", "name": "37. Icono Fideo", "default": true },
		"eff-38": { "type": "bool", "name": "38. Terremoto al Saltar", "default": true },
		"eff-39": { "type": "bool", "name": "39. Muerte Automatica (Auto-Kill)", "default": true },
		"eff-40": { "type": "bool", "name": "40. Audio Saturado (Earrape)", "default": true }
	}
}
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
        CCRenderTexture* m_renderTex = nullptr;
        CCNode* m_nineGridNode = nullptr;
        bool m_isRenderingGrid = false;

        ccColor3B m_savedColor = {255, 255, 255};
        bool m_hasSavedColor = false;
        float m_savedMusicVol = 0.5f;
        float m_savedSfxVol = 0.5f;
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
            case 11: return "Consejo: Enfoca la vista unicamente en el cuadro del centro.";
            case 12: return "Consejo: Es falso! Sigue saltando de memoria hasta que se quite.";
            case 13: return "Consejo: No te distraigas mirando si el cuadro DVD pega en la esquina.";
            case 14: return "Consejo: El filtro verde no cambia fisicas, juega normal.";
            case 15: return "Consejo: Voltea tu mente (o tu cabeza) 180 grados.";
            case 16: return "Consejo: Ahora el techo es tu suelo; lee de arriba hacia abajo.";
            case 17: return "Consejo: Fija la mirada en tu icono y no en los bordes que se mueven.";
            case 18: return "Consejo: Usa el centro de la pantalla como eje y no pierdas el ritmo.";
            case 19: return "Consejo: Ignora el temblor de camara, las plataformas siguen quietas.";
            case 20: return "Consejo: Con tanto zoom tendras menos tiempo de reaccion; salta rapido.";
            case 21: return "Consejo: Aprovecha el zoom cercano para ver mejor los pinchos.";
            case 22: return "Consejo: Aunque se vea ancho, las distancias de salto son las mismas.";
            case 23: return "Consejo: Aunque se vea estirado, tu hitbox no cambio.";
            case 24: return "Consejo: Guiate por los brillos y el ritmo de la cancion.";
            case 25: return "Consejo: Calcula tu posicion entre cada parpadeo del icono.";
            case 26: return "Consejo: Tu hitbox sigue siendo normal aunque te veas gigante.";
            case 27: return "Consejo: Recuerda que en mini saltas menos alto pero caes mas rapido.";
            case 28: return "Consejo: Preparate para saltar hacia abajo apenas cambie la gravedad.";
            case 29: return "Consejo: Que los colores disco no te hipnoticen; mira los pinchos.";
            case 30: return "Consejo: Salta mucho antes porque flotaras el doble en el aire.";
            case 31: return "Consejo: Con gravedad pesada caeras muy rapido; salta al borde.";
            case 32: return "Consejo: No te marees con el zoom y manten el timing.";
            case 33: return "Consejo: Ignora la deformacion de gelatina y sigue la musica.";
            case 34: return "Consejo: Haz zig-zag corto para sobrevivir con el Wave forzado.";
            case 35: return "Consejo: Calcula la inclinacion antes de saltar sobre pinchos.";
            case 36: return "Consejo: Te ves aplastado pero tu altura de salto sigue igual.";
            case 37: return "Consejo: Te ves flaco pero tu ancho de colision no cambio.";
            case 38: return "Consejo: Haz clics limpios y no entres en panico por la sacudida.";
            case 39: return "Consejo: Este era muerte segura... F en el chat.";
            case 40: return "Consejo: Baja un poco el volumen si te satura los oidos!";
            default: return "Consejo: Esquiva los pinchos y manten la concentracion!";
        }
    }
                        bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        if (FMODAudioEngine::sharedEngine()->getEffectsVolume() > 1.0f) {
            FMODAudioEngine::sharedEngine()->setEffectsVolume(0.5f);
        }
        if (FMODAudioEngine::sharedEngine()->getBackgroundMusicVolume() > 1.0f) {
            FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(0.5f);
        }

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
        for (int i = 1; i <= 40; i++) {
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
            case 11: m_fields->m_nineScreens = true; msg = "9 Pantallas"; break;
            case 12:
                if (m_fields->m_bsodLayer) m_fields->m_bsodLayer->setVisible(true);
                msg = "Pantallazo Azul (BSOD)"; break;
            case 13: m_fields->m_dvdMode = true; msg = "Logo DVD Rebotando"; break;
            case 14:
                if (m_fields->m_flashOverlay) { m_fields->m_flashOverlay->setColor({40, 175, 40}); m_fields->m_flashOverlay->setOpacity(115); }
                m_player1->setColor({155, 188, 15});
                msg = "Filtro Game Boy"; break;
            case 15: this->setRotation(180.0f); msg = "Pantalla de Cabeza (180)"; break;
            case 16: this->setScaleY(-1.0f); msg = "Espejo Vertical"; break;
            case 17: m_fields->m_drunkCam = true; msg = "Camara Borracha"; break;
            case 18: m_fields->m_spinScreen = true; msg = "Pantalla Giratoria 360"; break;
            case 19: m_fields->m_permaShake = true; msg = "Terremoto"; break;
            case 20: this->setScale(2.2f); msg = "Zoom Extremo"; break;
            case 21: this->setScale(1.6f); msg = "Zoom Cercano"; break;
            case 22: this->setScaleX(1.6f); this->setScaleY(1.0f); msg = "Pantalla Gordita"; break;
            case 23: this->setScaleX(1.0f); this->setScaleY(1.6f); msg = "Pantalla Estirada"; break;
            case 24:
                if (m_fields->m_flashOverlay) { m_fields->m_flashOverlay->setColor({0, 0, 0}); m_fields->m_flashOverlay->setOpacity(235); }
                msg = "Apagon Total"; break;
            case 25: m_fields->m_blinkIcon = true; msg = "Icono Parpadeante"; break;
            case 26: m_fields->m_giantIcon = true; msg = "Icono Gigante"; break;
            case 27: m_player1->togglePlayerScale(true, true); msg = "Modo Mini"; break;
            case 28: m_player1->flipGravity(!m_player1->m_isUpsideDown, true); msg = "Gravedad Invertida"; break;
            case 29: m_fields->m_rainbowIcon = true; msg = "Disco 80s Arcoiris"; break;
            case 30: m_player1->m_gravityMod = 0.45f; msg = "Gravedad Lunar"; break;
            case 31: m_player1->m_gravityMod = 1.9f; msg = "Gravedad Pesada"; break;
            case 32: m_fields->m_breathZoom = true; msg = "Zoom Respiracion"; break;
            case 33: m_fields->m_jellyScreen = true; msg = "Efecto Gelatina"; break;
            case 34: m_player1->toggleDartMode(true, true); msg = "Wave Forzado"; break;
            case 35: this->setScale(1.35f); this->setSkewX(18.0f); msg = "Perspectiva Star Wars"; break;
            case 36: m_fields->m_pancakeIcon = true; msg = "Icono Panqueque"; break;
            case 37: m_fields->m_noodleIcon = true; msg = "Icono Fideo"; break;
            case 38: ChaosState::shakeOnJump = true; msg = "Terremoto al Saltar"; break;
            case 39: this->destroyPlayer(m_player1, nullptr); msg = "Muerte Automatica (Auto-Kill)"; break;
            case 40:
                m_fields->m_earrapeMode = true;
                if (!m_fields->m_audioBoosted) {
                    m_fields->m_savedMusicVol = std::min(1.0f, FMODAudioEngine::sharedEngine()->getBackgroundMusicVolume());
                    m_fields->m_savedSfxVol = std::min(1.0f, FMODAudioEngine::sharedEngine()->getEffectsVolume());
                    m_fields->m_audioBoosted = true;
                }
                FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(2.0f);
                FMODAudioEngine::sharedEngine()->setEffectsVolume(2.0f);
                msg = "Audio Saturado (Earrape)"; break;
        }
m_fields->m_lastEffectText = msg;
m_fields->m_activeEffectTimer = 8.0f;
}
};
