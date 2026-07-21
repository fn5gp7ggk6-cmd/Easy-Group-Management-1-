#include "GroupScannerPopup.hpp"
#include "Geode/cocos/CCDirector.h"
#include "Geode/cocos/cocoa/CCObject.h"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/cocos/menu_nodes/CCMenu.h"
#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/ui/Popup.hpp"
#include "GroupScanner.hpp"
#include "WastedGroupNode.hpp"
#include <cstddef>

GroupScannerPopup* GroupScannerPopup::create() {
    auto ret = new GroupScannerPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool GroupScannerPopup::init() {
    if (!Popup::init(370.f, 240.f)) return false;

    auto winSize = CCDirector::get()->getWinSize();

    this->m_page = 0;

    this->setID("group-scanner-popup");

    this->m_title = CCLabelBMFont::create("Wasted Groups", "bigFont.fnt");
    this->m_title->setID("title");
    this->m_title->setPosition({winSize.width / 2, 280.f});
    this->m_title->setScale(0.75f);
    this->addChild(m_title);

    this->m_nextPageMenu = CCMenu::create();
    this->m_nextPageMenu->setID("next-page-menu");
    this->m_nextPageMenu->setPositionX(winSize.width / 2 + 210.f);
    this->addChild(this->m_nextPageMenu);
    if (GroupScanner::get()->m_wastedGroupVec.size() <= ((this->m_page + 1) * 15))
        this->m_nextPageMenu->setVisible(false);

    auto nextPageSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
    nextPageSpr->setFlipX(true);

    this->m_nextPageBtn = CCMenuItemSpriteExtra::create(
        nextPageSpr,
        this,
        menu_selector(GroupScannerPopup::onNextPage)
    );
    this->m_nextPageBtn->setID("next-page-button");
    this->m_nextPageMenu->addChild(this->m_nextPageBtn);

    this->m_prevPageMenu = CCMenu::create();
    this->m_prevPageMenu->setID("previous-page-menu");
    this->m_prevPageMenu->setPositionX(winSize.width / 2 - 210.f);
    this->addChild(this->m_prevPageMenu);
    this->m_prevPageMenu->setVisible(false);

    this->m_prevPageBtn = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png"),
        this,
        menu_selector(GroupScannerPopup::onPrevPage)
    );
    this->m_prevPageBtn->setID("previous-page-button");
    this->m_prevPageMenu->addChild(this->m_prevPageBtn);

    this->m_mainMenu = CCMenu::create();
    this->m_mainMenu->setID("main-menu");
    this->m_mainMenu->setPosition({-140.f, 70.f});
    this->addChild(m_mainMenu);

    this->loadWastedGroupNodes();

    return true;
}

void GroupScannerPopup::loadWastedGroupNodes() {
    auto gs = GroupScanner::get();

    if (gs->m_wastedGroupVec.empty()) return;

    for (size_t y = 0; y < 3; ++y) {
        for (size_t x = 0; x < 5; ++x) {
            size_t i = y * 5 + x + (this->m_page * 15);

            if (i > (gs->m_wastedGroupVec.size() - 1)) return;

            auto nodeInfo = gs->m_wastedGroupVec[i];
            auto objectCount = (
                (nodeInfo.isTrigger)
                ? gs->m_triggerGroupFrequency[nodeInfo.groupID]
                : gs->m_objectGroupFrequency[nodeInfo.groupID]
            );

            auto wastedGroupNode = WastedGroupNode::create(objectCount, nodeInfo.groupID, nodeInfo.isTrigger);
            wastedGroupNode->setID("wasted-group-node");
            wastedGroupNode->setPosition({(x * 70.f), (y * -70.f)});
            this->m_mainMenu->addChild(wastedGroupNode);
        }
    }
}

void GroupScannerPopup::onNextPage(CCObject* sender) {
    ++this->m_page;
    this->m_prevPageMenu->setVisible(true);
    if (GroupScanner::get()->m_wastedGroupVec.size() <= ((this->m_page + 1) * 15))
        this->m_nextPageMenu->setVisible(false);

    this->m_mainMenu->removeAllChildren();
    this->loadWastedGroupNodes();
}

void GroupScannerPopup::onPrevPage(CCObject* sender) {
    if (this->m_page <= 1) this->m_prevPageMenu->setVisible(false);
    
    if (this->m_page == 0) return;

    --this->m_page;
    this->m_nextPageMenu->setVisible(true);

    this->m_mainMenu->removeAllChildren();
    this->loadWastedGroupNodes();
}