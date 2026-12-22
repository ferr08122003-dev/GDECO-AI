
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(DecoAIEditorUI, EditorUI) {

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        if (m_copyBtn) {
            auto sprite = ButtonSprite::create(
                "DecoAI",
                "goldFont.fnt",
                "GJ_button_01.png",
                0.7f
            );

            auto button = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(DecoAIEditorUI::onDecoAI)
            );

            auto parent = m_copyBtn->getParent();

            if (parent && button) {
                auto pos = m_copyBtn->getPosition();

                button->setPosition({
                    pos.x + m_copyBtn->getContentSize().width + 4.0f,
                    pos.y
                });

                parent->addChild(button, m_copyBtn->getZOrder() + 1);
            }
        }

        return true;
    }

    void onDecoAI(CCObject*) {
        FLAlertLayer::create(
            "DecoAI",
            "Welcome to DecoAI! The decoration assistant is coming soon.",
            "OK"
        )->show();
    }
};
