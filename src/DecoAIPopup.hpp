
#pragma once

#include <Geode/Geode.hpp>
#include <matjson.hpp>

#include <string>
#include <algorithm>
#include <set>
#include <utility>
#include <cmath>

#include "AIClient.hpp"

using namespace geode::prelude;


// ==========================================
// VENTANA DE RESULTADOS
// ==========================================

class DecoAIResultPopup : public geode::Popup {

protected:

    bool init(const std::string& result) {

        if (!geode::Popup::init(420.f, 280.f))
            return false;

        this->setTitle("DecoAI - AI Response");

        auto size = m_mainLayer->getContentSize();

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

        scroll->setPosition({0.f, 0.f});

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
    // GENERAR ESTRUCTURAS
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

        if (accessToken.empty()) {

            FLAlertLayer::create(
                "DecoAI",
                "Cloudflare access token is missing.",
                "OK"
            )->show();

            return;
        }

        EditorUI* editor = m_editorUI;

        DecoAI::AIClient::generate(
            prompt,
            accessToken,

            [editor](bool success, std::string response) {

                if (!success) {

                    auto popup =
                        DecoAIResultPopup::createResult(
                            "AI CONNECTION ERROR\n\n" + response
                        );

                    if (popup)
                        popup->show();

                    return;
                }

                if (!editor || !editor->m_editorLayer) {

                    FLAlertLayer::create(
                        "DecoAI",
                        "Editor is no longer available.",
                        "OK"
                    )->show();

                    return;
                }

                auto parsed = matjson::parse(response);

                if (!parsed) {

                    FLAlertLayer::create(
                        "DecoAI",
                        "Could not parse AI JSON.",
                        "OK"
                    )->show();

                    return;
                }

                auto data = parsed.unwrap();

                auto objectsResult =
                    data["objects"].asArray();

                if (!objectsResult) {

                    FLAlertLayer::create(
                        "DecoAI",
                        "Invalid decoration objects.",
                        "OK"
                    )->show();

                    return;
                }

                auto objects = objectsResult.unwrap();

                auto winSize =
                    CCDirector::sharedDirector()->getWinSize();

                cocos2d::CCPoint screenCenter = {
                    winSize.width / 2.f,
                    winSize.height / 2.f
                };

                auto centerPosition =
                    editor->m_editorLayer->convertToNodeSpace(
                        screenCenter
                    );

                int created = 0;
                int skipped = 0;

                std::set<std::pair<int, int>> usedPositions;

                for (const auto& obj : objects) {

                    std::string type =
                        obj["type"].asString().unwrapOr("");

                    if (type != "block") {
                        skipped++;
                        continue;
                    }

                    int gridX = static_cast<int>(
                        std::round(
                            obj["x"].asDouble().unwrapOr(0.0)
                        )
                    );

                    int gridY = static_cast<int>(
                        std::round(
                            obj["y"].asDouble().unwrapOr(0.0)
                        )
                    );

                    gridX = std::max(-30, std::min(30, gridX));
                    gridY = std::max(-30, std::min(30, gridY));

                    auto key = std::make_pair(gridX, gridY);

                    if (usedPositions.count(key)) {
                        skipped++;
                        continue;
                    }

                    usedPositions.insert(key);

                    // CONVERSIÓN CORRECTA:
                    // 1 = 10, 2 = 20, -1 = -10, -2 = -20.

                    float x = static_cast<float>(gridX) * 10.f;
                    float y = static_cast<float>(gridY) * 10.f;

                    cocos2d::CCPoint targetPosition = {
                        centerPosition.x + x,
                        centerPosition.y + y
                    };

                    // Crear en las coordenadas calculadas.

                    auto gameObject =
                        editor->createObject(
                            1,
                            targetPosition
                        );

                    if (gameObject)
                        created++;
                    else
                        skipped++;
                }

                std::string result =
                    "AI GENERATION SUCCESSFUL!\n\n";

                result += "Created blocks: ";
                result += std::to_string(created);

                result += "\nSkipped objects: ";
                result += std::to_string(skipped);

                result += "\n\n";
                result += response;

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
