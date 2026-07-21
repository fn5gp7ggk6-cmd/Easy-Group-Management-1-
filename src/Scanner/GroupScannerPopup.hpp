#pragma once

#include "Geode/cocos/cocoa/CCObject.h"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/cocos/menu_nodes/CCMenu.h"
#include "Geode/ui/Popup.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class GroupScannerPopup : public Popup {
private:
    size_t m_page;

    CCLabelBMFont* m_title;
    CCMenu* m_nextPageMenu;
    CCMenuItemSpriteExtra* m_nextPageBtn;
    CCMenu* m_prevPageMenu;
    CCMenuItemSpriteExtra* m_prevPageBtn;

    CCMenu* m_mainMenu;

    virtual bool init();
public:
    static GroupScannerPopup* create();

    void loadWastedGroupNodes();

    void onNextPage(CCObject* sender);
    void onPrevPage(CCObject* sender);
};