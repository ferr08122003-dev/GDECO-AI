
#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <algorithm>

#include "PromptPlanner.hpp"

using namespace geode::prelude;


// ==========================================
// VENTANA DE RESULTADOS
// ==========================================

class DecoAIResultPopup : public geode::Popup {

protected:

    bool init(const std::string& result) {

        if (!geode::Popup::init(420.f, 260.f))
            return false;

        this->setTitle("DecoAI - Generation Plan");

        auto label = CCLabelBMFont::create(
            result.c_str(),
            "chatFont.fnt",
            350.f,
            cocos2d::kCCTextAlignmentLeft
        );

        if (!label)
            return false;

        label->setAnchorPoint({0.5f, 0.5f});

        float maxWidth = 350.f;
        float maxHeight = 125.f;

        float originalWidth = label->getContentSize().width;
        float originalHeight = label->getContentSize().height;

        if (originalWidth <= 0.f || originalHeight <= 0.f)
            return false;

        float scale = std::min(
            0.45f,
            std::min(
                maxWidth / originalWidth,
                maxHeight / originalHeight
            )
        );

        label->setScale(scale);

        auto size = m_mainLayer->getContentSize();

        label->setPosition({
            size.width / 2.f,
            size.height / 2.f + 18.f
        });

        m_mainLayer->addChild(label);

        return true;
    }

public:

    static DecoAIResultPopup* createResult(
        const std::string& result
    ) {

        auto ret = new DecoAIResultPopup();

        if (ret && ret->init(result)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};


// ==========================================
// VENTANA PRINCIPAL DE DECOAI
// ==========================================

class DecoAIPopup : public Popup {

protected:

    CCTextInputNode* m_prompt = nullptr;
    EditorUI* m_editorUI = nullptr;

    bool init(EditorUI* editorUI) {

        if (!editorUI)
            return false;

        m_editorUI = editorUI;

        if (!Popup::init(360.f, 230.f))
            return false;

        this->setTitle("Fernando's AI Decorator");

        auto size = m_mainLayer->getContentSize();
        float cx = size.width / 2.f;

        auto promptLabel = CCLabelBMFont::create(
            "Describe your decoration:",
            "bigFont.fnt"
        );

        promptLabel->setScale(0.45f);
        promptLabel->setPosition({cx, 165.f});
        m_mainLayer->addChild(promptLabel);

        m_prompt = CCTextInputNode::create(
            290.f,
            30.f,
            "Write your prompt here...",
            "bigFont.fnt"
        );

        m_prompt->setPosition({cx, 125.f});
        m_mainLayer->addChild(m_prompt);

        auto quality = CCLabelBMFont::create(
            "Visual quality: ALL",
            "bigFont.fnt"
        );

        quality->setScale(0.5f);
        quality->setPosition({cx - 75.f, 82.f});
        m_mainLayer->addChild(quality);

        auto scope = CCLabelBMFont::create(
            "Scope: BOTH",
            "bigFont.fnt"
        );

        scope->setScale(0.5f);
        scope->setPosition({cx + 85.f, 82.f});
        m_mainLayer->addChild(scope);

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(menu);

        auto generateSprite = ButtonSprite::create(
            "GENERATE",
            "goldFont.fnt",
            "GJ_button_01.png",
            0.8f
        );

        auto generateButton = CCMenuItemSpriteExtra::create(
            generateSprite,
            this,
            menu_selector(DecoAIPopup::onGenerate)
        );

        generateButton->setPosition({cx, 35.f});
        menu->addChild(generateButton);

        return true;
    }


    // ======================================
    // APLICAR COLOR AL BLOQUE
    // ======================================

    void applyDetectedColor(
        GameObject* object,
        const std::string& color
    ) {

        if (!object)
            return;

        if (color == "azul") {
            object->setObjectColor(
                cocos2d::ccColor3B{0, 0, 255}
            );
        }
        else if (color == "rojo") {
            object->setObjectColor(
                cocos2d::ccColor3B{255, 0, 0}
            );
        }
        else if (color == "verde") {
            object->setObjectColor(
                cocos2d::ccColor3B{0, 255, 0}
            );
        }
        else if (color == "morado") {
            object->setObjectColor(
                cocos2d::ccColor3B{160, 32, 240}
            );
        }
        else if (color == "amarillo") {
            object->setObjectColor(
                cocos2d::ccColor3B{255, 255, 0}
            );
        }
        else if (color == "naranja") {
            object->setObjectColor(
                cocos2d::ccColor3B{255, 140, 0}
            );
        }
        else if (color == "rosa") {
            object->setObjectColor(
                cocos2d::ccColor3B{255, 105, 180}
            );
        }
        else if (color == "blanco") {
            object->setObjectColor(
                cocos2d::ccColor3B{255, 255, 255}
            );
        }
        else if (color == "negro") {
            object->setObjectColor(
                cocos2d::ccColor3B{0, 0, 0}
            );
        }
    }


    // ======================================
    // GENERAR OBJETO ALINEADO A LA CUADRICULA
    // ======================================

    void onGenerate(CCObject*) {

        std::string prompt = m_prompt->getString();

        if (prompt.empty()) {

            FLAlertLayer::create(
                "DecoAI",
                "Please write a decoration prompt first.",
                "OK"
            )->show();

            return;
        }

        if (!m_editorUI || !m_editorUI->m_editorLayer) {

            FLAlertLayer::create(
                "DecoAI",
                "Editor not available.",
                "OK"
            )->show();

            return;
        }

        // Analizar el prompt.
        auto plan =
            DecoAI::PromptPlanner::createPlan(prompt);

        // Obtener el centro de la pantalla.
        auto winSize =
            CCDirector::sharedDirector()->getWinSize();

        cocos2d::CCPoint screenCenter = {
            winSize.width / 2.f,
            winSize.height / 2.f
        };

        // Convertir pantalla a coordenadas del nivel.
        auto levelPosition =
            m_editorUI->m_editorLayer->convertToNodeSpace(
                screenCenter
            );

        // Ajustar a la cuadrícula.
        auto snappedPosition =
            m_editorUI->getGridSnappedPos(levelPosition);

        // Crear bloque estándar.
        auto object = m_editorUI->createObject(
            1,
            snappedPosition
        );

        if (!object) {

            FLAlertLayer::create(
                "DecoAI",
                "Could not create the test block.",
                "OK"
            )->show();

            return;
        }

        // Aplicar el color detectado.
        applyDetectedColor(object, plan.color);

        // Preparar resultado.
        std::string result;

        result += "OBJECT CREATED SUCCESSFULLY!\n\n";

        result += "GRID ALIGNMENT: ENABLED\n\n";

        result += "DETECTED STYLE: ";
        result += plan.style;
        result += "\n\n";

        result += "DETECTED COLOR: ";
        result += plan.color;
        result += "\n\n";

        result += "YOUR PROMPT:\n";
        result += plan.description;
        result += "\n\n";

        result += "DECORATION SUGGESTIONS:\n";

        for (const auto& suggestion : plan.suggestions) {
            result += "- ";
            result += suggestion;
            result += "\n";
        }

        auto resultPopup =
            DecoAIResultPopup::createResult(result);

        if (resultPopup)
            resultPopup->show();
    }


public:

    static DecoAIPopup* createPopup(EditorUI* editorUI) {

        auto ret = new DecoAIPopup();

        if (ret && ret->init(editorUI)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};
