/*
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/loader/Log.hpp"
#include "Geode/modify/Modify.hpp"
#include "Geode/utils/cocos.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/SetupTriggerPopup.hpp>

using namespace geode::prelude;

class $modify(SetupTriggerPopup) {
    static void onModify(auto& self) {
        static_cast<void>(
            self.setHookPriorityPost("SetupTriggerPopup::init", Priority::VeryEarly)
        );
    }

    bool init(EffectGameObject* trigger, CCArray* triggers, float width, float height, int background) {
        if (!SetupTriggerPopup::init(trigger, triggers, width, height, background)) return false;

        this->runAction(CCSequence::create(
            CCDelayTime::create(0.f),
            CallFuncExt::create([this](){
                size_t i = 0;
                while (true) {
                    auto a = this->m_mainLayer->getChildByType<CCLabelBMFont>(i);
                    if (!a) return;

                    const bool isGroup =
                        std::string(a->getString()).contains("Group") ||
                        std::string(a->getString()).contains("Center") ||
                        std::string(a->getString()).contains("Target");

                    const std::string start = ((isGroup) ? "\033[31m" : "");
                    const std::string end = ((isGroup) ? "\033[0m" : "");

                    log::info("{}{} | {}{}", start, i, a->getString(), end);

                    ++i;
                }
            }),
            nullptr
        ));

        return true;
    }
};
*/