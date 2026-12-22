
#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <algorithm>

#include "AIClient.hpp"

using namespace geode::prelude;


// ==========================================
// VENTANA DE RESULTADOS
// ==========================================

class DecoAIResultPopup : public geode::Popup {

protected:

    bool init(const std::string& result) {

        if (!geode::Popup::init(420.f, 260.f))
            return false;

        this->setTitle("DecoAI - AI Response");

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

    // ======================================
    // TOKEN DE ACCESO DE CLOUDFLARE
    // ======================================

    static const std::string& getAccessToken() {

        static const std::string token =
            "PEGA_AQUI_TU_DECOAI_ACCESS_TOKEN";

        return token;
    }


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
    // CONECTAR CON LA INTELIGENCIA ARTIFICIAL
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

        const std::string accessToken = getAccessToken();

        if (accessToken == "PEGA_AQUI_TU_DECOAI_ACCESS_TOKEN") {

            FLAlertLayer::create(
                "DecoAI",
                "You must configure your Cloudflare access token first.",
                "OK"
            )->show();

            return;
        }

        // Enviar el prompt al servidor.

        DecoAI::AIClient::generate(
            prompt,
            accessToken,

            [](bool success, std::string response) {

                if (!success) {

                    std::string error =
                        "AI CONNECTION ERROR:\n\n";

                    error += response;

                    if (error.size() > 1000)
                        error.resize(1000);

                    FLAlertLayer::create(
                        "DecoAI",
                        error.c_str(),
                        "OK"
                    )->show();

                    return;
                }

                // Mostrar la respuesta real del servidor.

                std::string result =
                    "AI GENERATION SUCCESSFUL!\n\n";

                result += "SERVER RESPONSE:\n\n";
                result += response;

                if (result.size() > 1100) {
                    result.resize(1100);
                    result += "\n\n[Response shortened]";
                }

                auto popup =
                    DecoAIResultPopup::createResult(result);

                if (popup)
                    popup->show();
            }
        );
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
