
#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <algorithm>

#include "PromptPlanner.hpp"

using namespace geode::prelude;


// ==========================================
// VENTANA HORIZONTAL DE RESULTADOS
// ==========================================

class DecoAIResultPopup : public geode::Popup {

protected:

    bool init(const std::string& result) {

        if (!geode::Popup::init(420.f, 260.f))
            return false;

        this->setTitle("DecoAI - Generation Plan");

        auto label = cocos2d::CCLabelBMFont::create(
            result.c_str(),
            "chatFont.fnt",
            360.f,
            cocos2d::kCCTextAlignmentLeft
        );

        if (!label)
            return false;

        label->setAnchorPoint({0.5f, 0.5f});

        // Limites disponibles para el texto
        float maxWidth = 360.f;
        float maxHeight = 170.f;

        float originalWidth = label->getContentSize().width;
        float originalHeight = label->getContentSize().height;

        // Calcular escala automática
        float scaleX = maxWidth / originalWidth;
        float scaleY = maxHeight / originalHeight;

        float scale = std::min(
            0.55f,
            std::min(scaleX, scaleY)
        );

        label->setScale(scale);

        // Centrar el texto
        auto size = m_mainLayer->getContentSize();

        label->setPosition({
            size.width / 2.f,
            size.height / 2.f - 5.f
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

    bool init() {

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
    // GENERAR PLAN DE DECORACION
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

        auto plan = DecoAI::PromptPlanner::createPlan(prompt);

        std::string result;

        result += "DETECTED STYLE: ";
        result += plan.style;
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

    static DecoAIPopup* createPopup() {

        auto ret = new DecoAIPopup();

        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};
