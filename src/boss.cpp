#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(BossEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto win = CCDirector::get()->getWinSize();
        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Jefe"), this,
            menu_selector(BossEditorUI::onBoss)
        );
        auto menu = CCMenu::create();
        menu->addChild(button);
        menu->setPosition({win.width / 2, win.height - 60.f});
        this->addChild(menu, 100);
        return true;
    }

    void onBoss(CCObject*) {
        // # = bloque, ^ = pincho, o = sierra
        static const char* boss[10] = {
            "^             ^",
            "##           ##",
            " ##  ^^^^^  ## ",
            "  ###########  ",
            "  # o ### o #  ",
            "  ###########  ",
            "   #^ ^#^ ^#   ",
            "## #       # ##",
            "## ######### ##",
            "^^   # # #   ^^"
        };

        auto win = CCDirector::get()->getWinSize();
        auto center = m_editorLayer->m_objectLayer->convertToNodeSpace(
            {win.width / 2, win.height / 2}
        );
        float left = std::floor(center.x / 30.f) * 30.f - 195.f;
        float top = std::max(std::floor(center.y / 30.f) * 30.f - 135.f, 15.f) + 270.f;

        for (int row = 0; row < 10; row++) {
            for (int col = 0; col < 15; col++) {
                char c = boss[row][col];
                if (c == ' ') continue;
                int id = c == '#' ? 1 : (c == '^' ? 8 : 98);
                m_editorLayer->createObject(
                    id, {left + col * 30.f, top - row * 30.f}, false
                );
            }
        }
    }
};
