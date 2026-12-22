
#pragma once
#include "PromptPlanner.hpp"
#include <Geode/Geode.hpp>

class DecoAIResultPopup : public Popup {
protected:
    bool init(const std::string& result) {
        if (!Popup::init(420.f, 260.f))
            return false;

        this->setTitle("DecoAI - Generation Plan");

        auto scroll = ScrollLayer::create({380.f, 190.f});
        scroll->setPosition({20.f, 35.f});
        m_mainLayer->addChild(scroll);

        auto label = CCLabelBMFont::create(
            result.c_str(),
            "chatFont.fnt",
            350.f,
            kCCTextAlignmentLeft
        );

        label->setScale(0.55f);
        label->setAnchorPoint({0.f, 1.f});

        float textHeight = label->getContentSize().height * 0.55f;
        float contentHeight = std::max(190.f, textHeight + 24.f);

        scroll->m_contentLayer->setContentSize({
            380.f,
            contentHeight
        });

        label->setPosition({
            15.f,
            contentHeight - 12.f
        });

        scroll->m_contentLayer->addChild(label);
        scroll->moveToTop();

        return true;
    }

public:
    static DecoAIResultPopup* createResult(const std::string& result) {
        auto ret = new DecoAIResultPopup();

        if (ret && ret->init(result)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};

using namespace geode::prelude;

class DecoAIPopup : public Popup {
protected:
    CCTextInputNode* m_prompt = nullptr;

    bool init() {
        if (!Popup::init(360.f, 230.f))
            return false;

        this->setTitle("Fernando's AI Decorator");

        auto size = m_mainLayer->getContentSize();
        float cx = size.width / 2;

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
        menu->setPosition({0, 0});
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
    result += "Detected style: " + plan.style + "\n\n";
    result += "Your prompt:\n" + plan.description + "\n\n";
    result += "Decoration suggestions:\n";

    for (const auto& suggestion : plan.suggestions) {
        result += "- " + suggestion + "\n";
    }

    FLAlertLayer::create(
        "DecoAI - Generation Plan",
        result.c_str(),
        "OK"
    )->show();
}
public:
    static DecoAIPopup* createPopup() {
        auto ret = new DecoAIPopup();

        if (ret->init()) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};
