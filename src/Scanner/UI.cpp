#include <Geode/Geode.hpp>
#include "Geode/cocos/CCDirector.h"
#include "Geode/cocos/cocoa/CCObject.h"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/ui/BasedButtonSprite.hpp"
#include "GroupScanner.hpp"
#include "GroupScannerPopup.hpp"
#include <Geode/modify/EditorPauseLayer.hpp>
#include <string>

using namespace geode::prelude;

class $modify(HookedEditorPauseLayer, EditorPauseLayer) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorPauseLayer::init(layer)) return false;
        
        auto winSize = CCDirector::get()->getWinSize();

        auto menu = CCMenu::create();
        menu->setID("group-scan-menu"_spr);
        menu->setPosition({winSize.width / 2 - 30.f, winSize.height - 25.f});
        this->addChild(menu, 10);

        auto scanBtn = CCMenuItemSpriteExtra::create(
            CircleButtonSprite::create(
                CCLabelBMFont::create("Wasted Groups", "bigFont.fnt", 10),
                CircleBaseColor::Green,
                CircleBaseSize::Small
            ),
            this,
            menu_selector(HookedEditorPauseLayer::onScanBtn)
        );
        scanBtn->setID("group-scan-button");
        menu->addChild(scanBtn);

        return true;
    }

    void onScanBtn(CCObject* sender) {
        GroupScanner::get()->scan(this->m_editorLayer->getAllObjects());

        auto popup = GroupScannerPopup::create();
        popup->m_noElasticity = true;
        popup->show();
    }
};