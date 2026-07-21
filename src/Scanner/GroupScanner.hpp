#pragma once

#include <Geode/Geode.hpp>
#include <array>
#include <cstdint>
#include <vector>

using namespace geode::prelude;

class GroupScanner {
private:
    static GroupScanner* s_instance;

    GroupScanner() = default;

    struct WastedGroupInfo {
        uint16_t groupID = 0;
        bool isTrigger = false;
    };
public:
    GroupScanner(const GroupScanner&) = delete;
    GroupScanner& operator=(const GroupScanner&) = delete;

    static GroupScanner* get();

    // objectGroupFrequency[ groupID ] -> frequency
    std::array<uint16_t, 10000> m_objectGroupFrequency;
    std::array<uint16_t, 10000> m_triggerGroupFrequency;

    std::vector<WastedGroupInfo> m_wastedGroupVec;

    void scan(CCArray* objectsArr);

    void scanGroups(CCArray* objectsArr);
    void getWastedGroups();
};