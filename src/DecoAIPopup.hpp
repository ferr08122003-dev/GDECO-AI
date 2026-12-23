
#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <algorithm>

#include "AIClient.hpp"

using namespace geode::prelude;


// ==========================================
// VENTANA DE RESULTADOS CON SCROLL
// ==========================================

class DecoAIResultPopup : public geode::Popup {

protected:

    bool init(const std::string& result) {

        if (!geode::Popup::init(420.f, 280.f))
            return false;

        this->setTitle("DecoAI - AI Response");

        auto size = m_mainLayer->getContentSize();

        // Área visible del texto.

        float areaWidth = size.width - 45.f;
        float areaHeight = size.height - 85.f;

        auto clipNode = CCClippingNode::create();

        if (!clipNode)
            return false;

        auto stencil = CCLayerColor::create(
            {255, 255, 255, 255}
        );

        stencil->setContentSize({
            areaWidth,
            areaHeight
        });

        stencil->setAnchorPoint({0.f, 0.f});

        clipNode->setStencil(stencil);

        clipNode->setContentSize({
            areaWidth,
            areaHeight
        });

        clipNode->setPosition({
            (size.width - areaWidth) / 2.f,
            45.f
        });

        m_mainLayer->addChild(clipNode);

        // Texto completo sin límite de caracteres.

        auto label = CCLabelBMFont::create(
            result.c_str(),
            "chatFont.fnt",
            areaWidth - 12.f,
            cocos2d::kCCTextAlignmentLeft
        );

        if (!label)
            return false;

        label->setAnchorPoint({0.f, 1.f});
        label->setScale(0.48f);

        float textHeight =
            label->getContentSize().height * label->getScale();

        float textWidth =
            label->getContentSize().width * label->getScale();

        label->setPosition({
            6.f,
            std::max(areaHeight, textHeight) - 5.f
        });

        auto content = CCNode::create();

        content->setContentSize({
            textWidth,
            std::max(areaHeight, textHeight)
        });

        content->addChild(label);

        clipNode->addChild(content);

        // Scroll vertical.

        auto scroll = CCScrollView::create(
            CCSize(areaWidth, areaHeight)
        );

        if (!scroll)
            return false;

        scroll->setDirection(
            cocos2d::extension::kCCScrollViewDirectionVertical
        );

        scroll->setContainer(content);

        scroll->setContentSize({
            areaWidth,
            std::max(areaHeight, textHeight)
        });

        scroll->setPosition({
            0.f,
            0.f
        });

        clipNode->addChild(scroll);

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
    // TOKEN DE CLOUDFLARE DESDE GEODE
    // ======================================

    static std::string getAccessToken() {

        return Mod::get()->getSettingValue<std::string>(
            "access-token"
        );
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
                "Cloudflare access token is missing. Configure it in DecoAI settings.",
                "OK"
            )->show();

            return;
        }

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
