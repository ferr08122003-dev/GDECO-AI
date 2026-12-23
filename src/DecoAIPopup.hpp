
#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <algorithm>

#include "AIClient.hpp"

using namespace geode::prelude;


// ==========================================
// VENTANA DE RESULTADOS MEJORADA
// ==========================================

class DecoAIResultPopup : public geode::Popup {

protected:

    bool init(const std::string& result) {

        if (!geode::Popup::init(420.f, 260.f))
            return false;

        this->setTitle("DecoAI - AI Response");

        auto size = m_mainLayer->getContentSize();

        std::string displayText = result;

        // Limitar texto para mantenerlo legible.
        if (displayText.size() > 260) {
            displayText.resize(260);
            displayText += "\n\n[Texto acortado]";
        }

        auto label = CCLabelBMFont::create(
            displayText.c_str(),
            "chatFont.fnt",
            350.f,
            cocos2d::kCCTextAlignmentCenter
        );

        if (!label)
            return false;

        label->setAnchorPoint({0.5f, 0.5f});

        float originalHeight =
            label->getContentSize().height;

        if (originalHeight <= 0.f)
            return false;

        float scale = std::min(
            0.75f,
            150.f / originalHeight
        );

        label->setScale(scale);

        label->setPosition({
            size.width / 2.f,
            size.height / 2.f + 5.f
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


    // ======================================
    // TOKEN DE CLOUDFLARE
    // ======================================

    static const std::string& getAccessToken() {

        static const std::string token =
            "ValorVariableSecreto";

        return token;
    }


    // ======================================
    // INICIALIZAR VENTANA
    // ======================================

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
    // GENERAR DECORACION CON GROQ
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


        const std::string accessToken =
            getAccessToken();


        if (accessToken.empty()) {

            FLAlertLayer::create(
                "DecoAI",
                "Cloudflare access token is missing.",
                "OK"
            )->show();

            return;
        }


        // Enviar solicitud al servidor.

        DecoAI::AIClient::generate(
            prompt,
            accessToken,

            [](bool success, std::string response) {

                std::string result;


                if (!success) {

                    result =
                        "AI CONNECTION ERROR\n\n";

                    result += response;

                } else {

                    result =
                        "AI GENERATION SUCCESSFUL!\n\n";

                    result +=
                        "Groq AI response received.\n\n";

                    result += response;
                }


                auto popup =
                    DecoAIResultPopup::createResult(result);

                if (popup)
                    popup->show();
            }
        );
    }


public:

    static DecoAIPopup* createPopup(
        EditorUI* editorUI
    ) {

        auto ret = new DecoAIPopup();

        if (ret && ret->init(editorUI)) {

            ret->autorelease();

            return ret;
        }

        delete ret;

        return nullptr;
    }
};
