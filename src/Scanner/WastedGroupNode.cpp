#include "WastedGroupNode.hpp"
#include "Geode/cocos/base_nodes/CCNode.h"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/cocos/menu_nodes/CCMenu.h"
#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/ui/NineSlice.hpp"
#include <cstddef>
#include <cstdint>
#include <string>

WastedGroupNode* WastedGroupNode::create(size_t objectCount, uint16_t groupID, bool isTrigger) {
    auto ret = new WastedGroupNode();
    if (ret->init(objectCount, groupID, isTrigger)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool WastedGroupNode::init(size_t objectCount, uint16_t groupID, bool isTrigger) {
    if (!CCNode::init()) return false;

    this->m_mainMenu = CCMenu::create();
    this->m_mainMenu->setID("main-menu");
    this->addChild(this->m_mainMenu);

    this->m_background = NineSlice::create("square02_001.png");
    this->m_background->setID("background");
    this->m_background->setContentSize({60.f, 60.f});
    this->m_background->setOpacity(100);
    this->m_mainMenu->addChild(this->m_background, 0);

    if (isTrigger) {
        this->m_icon = CCSprite::createWithSpriteFrameName("edit_eMoveComBtn_001.png");
    } else {
        this->m_icon = CCSprite::createWithSpriteFrameName("square_01_001.png");
    }
    this->m_icon->setID("icon");
    this->m_mainMenu->addChild(this->m_icon, 1);

    this->m_groupLabel = CCLabelBMFont::create(std::to_string(groupID).c_str(), "goldFont.fnt");
    this->m_groupLabel->setID("group-label");
    this->m_groupLabel->setScale(0.75f);
    this->m_groupLabel->setPositionY(-10.f);
    this->m_mainMenu->addChild(this->m_groupLabel, 2);

    const std::string objOrTrigger = (
        (isTrigger)
        ? "triggers"
        : "objects"
    );

    this->m_objectCountLabel = CCLabelBMFont::create(fmt::format("{} {}", objectCount, objOrTrigger).c_str(), "bigFont.fnt");
    this->m_objectCountLabel->setID("object-count-label");
    this->m_objectCountLabel->setScale(0.25f);
    this->m_objectCountLabel->setPositionY(-22.5f);
    this->m_mainMenu->addChild(this->m_objectCountLabel, 3);

    return true;
}