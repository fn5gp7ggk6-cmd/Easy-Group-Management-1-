#include "GroupScanner.hpp"
#include <cstddef>
#include <cstdint>

GroupScanner* GroupScanner::s_instance = nullptr;

GroupScanner* GroupScanner::get() {
    if (s_instance == nullptr) {
        s_instance = new GroupScanner();
    }
    return s_instance;
}

void GroupScanner::scan(CCArray* objectsArr) {
    this->scanGroups(objectsArr);

    this->getWastedGroups();
}

void GroupScanner::scanGroups(CCArray* objectsArr) {
    this->m_objectGroupFrequency.fill(0);
    this->m_triggerGroupFrequency.fill(0);

    if (!objectsArr) return;

    for (size_t i = 0; i < objectsArr->count(); ++i) {
        auto obj = static_cast<GameObject*>(objectsArr->objectAtIndex(i));
        if (!obj) continue;

        // object group scan

        if (obj->m_groups) {
            for (auto group : *obj->m_groups) {
                if (group == 0) continue;
                if (group >= 10000) continue;

                ++this->m_objectGroupFrequency[group];
            }
        }

        // trigger group scan

        if (!obj->m_isTrigger) continue;

        if (obj->m_objectID == 1006 || obj->m_objectID == 899) continue; // skips color trigger and pulse trigger
        
        auto triggerObj = static_cast<EffectGameObject*>(obj);
        if (!triggerObj) continue;

        if ((triggerObj->m_targetGroupID != 0) && (triggerObj->m_targetGroupID < 10000))
            ++this->m_triggerGroupFrequency[triggerObj->m_targetGroupID];

        if (triggerObj->m_centerGroupID != 0 && (triggerObj->m_centerGroupID < 10000))
            ++this->m_triggerGroupFrequency[triggerObj->m_centerGroupID];
    }
}

void GroupScanner::getWastedGroups() {
    this->m_wastedGroupVec.clear();

    for (uint16_t i = 0; i < 10000; ++i) {
        auto triggerGroup = this->m_triggerGroupFrequency[i];
        auto objectGroup = this->m_objectGroupFrequency[i];
        
        if (
            (triggerGroup == 0 && objectGroup == 0) ||
            (triggerGroup != 0 && objectGroup != 0)
        ) continue;

        this->m_wastedGroupVec.push_back({i, (objectGroup == 0)});
    }
}