#include "Geode/cocos/cocoa/CCObject.h"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Utils/GroupLabelsIndexes.hpp"
#include <Geode/Geode.hpp>
#include "Utils/LastUsedGroup.hpp"
#include <Geode/modify/SetupTriggerPopup.hpp>
#include <Geode/modify/SetGroupIDLayer.hpp>
#include <string>

using namespace geode::prelude;

class $modify(SetupTriggerPopup) {
    static void onModify(auto& self) {
        static_cast<void>(
            self.setHookPriorityPost("SetupTriggerPopup::init", Priority::VeryEarly)
        );
    }

    bool init(EffectGameObject* trigger, CCArray* triggers, float width, float height, int background, float verticalOffset) {
        if (!SetupTriggerPopup::init(trigger, triggers, width, height, background, verticalOffset)) return false;

        if (!Mod::get()->getSettingValue<bool>("show-last-group-label")) return true;
        
        this->runAction(CCSequence::create(
            CCDelayTime::create(0.f),
            CallFuncExt::create([this](){
                if (!this->m_gameObject) return;

                if (this->m_gameObject->m_objectID == trigger_object_id::TOUCH) {
                    auto label = this->getChildByType<CCLabelBMFont>(1);
                    if (!label) return;

                    label->setScale(label->getScale() / 1.5f);

                    label->setString(
                        fmt::format("{} ({})", label->getString(), lastUsedGroup).c_str()
                    );

                    return;
                }

                auto indexes = label_indexes::getLabelIndexes(this->m_gameObject->m_objectID);

                if (indexes.empty()) return;

                for (auto i : indexes) {
                    auto label = this->m_mainLayer->getChildByType<CCLabelBMFont>(i);
                    if (!label) continue;

                    label->setScale(label->getScale() / 1.5f);

                    label->setString(
                        fmt::format("{} ({})", label->getString(), lastUsedGroup).c_str()
                    );
                }
            }),
            nullptr
        ));

        return true;
    }
};

class $modify(HookedSetGroupIDLayer, SetGroupIDLayer) {
    bool init(GameObject* obj, CCArray* objs) {
        if (!SetGroupIDLayer::init(obj, objs)) return false;

        auto nextFreeMenu = this->getChildByIDRecursive("next-free-menu");
        if (!nextFreeMenu) return true;

        auto nextFreeBtn = nextFreeMenu->getChildByID("next-free-button");
        if (!nextFreeBtn) return true;

        auto nextFreeBtnPos = nextFreeBtn->getPosition();
        
        auto lastUsedBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Last Used", 50, true, "goldFont.fnt", "GJ_button_04.png", 25.f, 0.4f),
            this,
            menu_selector(HookedSetGroupIDLayer::onLastUsedBtn)
        );
        lastUsedBtn->setID("last-used-button");
        lastUsedBtn->setPosition({nextFreeBtnPos.x, nextFreeBtnPos.y + 30.f});
        nextFreeMenu->addChild(lastUsedBtn);

        auto resetGroupBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("0", 15, true, "goldFont.fnt", "GJ_button_04.png", 25.f, 0.4f),
            this,
            menu_selector(HookedSetGroupIDLayer::onResetGroupBtn)
        );
        resetGroupBtn->setID("reset-group-button");
        resetGroupBtn->setPosition({nextFreeBtnPos.x + 55.f, nextFreeBtnPos.y + 30.f});
        nextFreeMenu->addChild(resetGroupBtn);

        return true;
    }

    void onLastUsedBtn(CCObject* sender) {
        if (!this->m_groupIDInput) return;
        this->m_groupIDInput->setString(std::to_string(lastUsedGroup));
    }

    void onResetGroupBtn(CCObject* sender) {
        if (!this->m_groupIDInput) return;
        this->m_groupIDInput->setString("0");
    }
};
