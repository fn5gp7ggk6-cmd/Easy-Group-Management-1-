#pragma once

#include "Geode/cocos/base_nodes/CCNode.h"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/cocos/menu_nodes/CCMenu.h"
#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/ui/NineSlice.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class WastedGroupNode : public CCNode {
private:
    CCMenu* m_mainMenu;
    NineSlice* m_background;
    CCSprite* m_icon;
    CCLabelBMFont* m_groupLabel;
    CCLabelBMFont* m_objectCountLabel;

    virtual bool init(size_t objectCount, uint16_t groupID, bool isTrigger);
public:
    static WastedGroupNode* create(size_t objectCount, uint16_t groupID, bool isTrigger);
};