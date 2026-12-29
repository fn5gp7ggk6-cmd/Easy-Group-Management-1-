#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <algorithm>
#include <map>

using namespace geode::prelude;

namespace {

struct GroupInfo {
    int total = 0;
    int targetedBy = 0;
    std::map<int, int> contents; // object ID -> count
};

std::map<int, GroupInfo> collectGroups(CCArray* objects) {
    std::map<int, GroupInfo> groups;
    if (!objects) return groups;

    for (auto obj : CCArrayExt<GameObject*>(objects)) {
        if (obj->m_groups) {
            for (int group : *obj->m_groups) {
                if (group <= 0 || group >= 10000) continue;
                ++groups[group].total;
                ++groups[group].contents[obj->m_objectID];
            }
        }

        // color and pulse triggers can use the target field for color channels
        if (!obj->m_isTrigger || obj->m_objectID == 899 || obj->m_objectID == 1006) continue;

        auto trigger = static_cast<EffectGameObject*>(obj);
        int target = trigger->m_targetGroupID;
        int center = trigger->m_centerGroupID;
        if (target > 0 && target < 10000) ++groups[target].targetedBy;
        if (center > 0 && center < 10000 && center != target) ++groups[center].targetedBy;
    }
    return groups;
}

class GroupListPopup : public Popup {
protected:
    bool init(CCArray* objects) {
        if (!Popup::init(380.f, 260.f)) return false;
        this->setTitle("Groups");

        auto groups = collectGroups(objects);
        CCSize size{340.f, 200.f};
        constexpr float rowHeight = 44.f;

        auto scroll = ScrollLayer::create(size);
        scroll->setPosition({20.f, 16.f});
        m_mainLayer->addChild(scroll);

        float height = std::max(size.height, rowHeight * groups.size());
        scroll->m_contentLayer->setContentSize({size.width, height});

        if (groups.empty()) {
            auto label = CCLabelBMFont::create("No groups yet", "bigFont.fnt");
            label->setScale(0.5f);
            label->setPosition({size.width / 2, height / 2});
            scroll->m_contentLayer->addChild(label);
        }

        float y = height;
        for (auto const& [id, info] : groups) {
            y -= rowHeight;

            auto title = CCLabelBMFont::create(fmt::format("Group {}", id).c_str(), "goldFont.fnt");
            title->setScale(0.55f);
            title->setAnchorPoint({0.f, 0.5f});
            title->setPosition({4.f, y + 30.f});
            scroll->m_contentLayer->addChild(title);

            auto summary = CCLabelBMFont::create(
                fmt::format("{} inside, {} targeting", info.total, info.targetedBy).c_str(),
                "bigFont.fnt"
            );
            summary->setScale(0.25f);
            summary->setAnchorPoint({0.f, 0.5f});
            summary->setPosition({4.f, y + 12.f});
            scroll->m_contentLayer->addChild(summary);

            // icons of what is inside the group, with how many of each
            float x = 122.f;
            int shown = 0;
            for (auto const& [objectID, count] : info.contents) {
                if (shown == 6) {
                    auto more = CCLabelBMFont::create(
                        fmt::format("+{}", info.contents.size() - shown).c_str(), "bigFont.fnt"
                    );
                    more->setScale(0.3f);
                    more->setPosition({x, y + 22.f});
                    scroll->m_contentLayer->addChild(more);
                    break;
                }

                auto frame = ObjectToolbox::sharedState()->intKeyToFrame(objectID);
                if (auto icon = CCSprite::createWithSpriteFrameName(frame)) {
                    auto iconSize = icon->getContentSize();
                    float longest = std::max({iconSize.width, iconSize.height, 1.f});
                    icon->setScale(22.f / longest);
                    icon->setPosition({x, y + 27.f});
                    scroll->m_contentLayer->addChild(icon);
                }

                auto amount = CCLabelBMFont::create(fmt::format("x{}", count).c_str(), "bigFont.fnt");
                amount->setScale(0.25f);
                amount->setPosition({x, y + 9.f});
                scroll->m_contentLayer->addChild(amount);

                x += 32.f;
                ++shown;
            }
        }

        scroll->moveToTop();
        return true;
    }

public:
    static GroupListPopup* create(CCArray* objects) {
        auto ret = new GroupListPopup();
        if (ret->init(objects)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

} // namespace

class $modify(GroupListEditorUI, EditorUI) {
    struct Fields {
        CCMenu* menu = nullptr;
    };

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        // place the button one column to the left of "Edit Extras"
        auto extras = this->getChildByIDRecursive("edit-special-button");
        auto group = this->getChildByIDRecursive("edit-group-button");
        if (!extras || !group) return true;

        auto extrasPos = this->convertToNodeSpace(
            extras->getParent()->convertToWorldSpace(extras->getPosition())
        );
        auto groupPos = this->convertToNodeSpace(
            group->getParent()->convertToWorldSpace(group->getPosition())
        );

        auto sprite = ButtonSprite::create("Groups", 30, true, "goldFont.fnt", "GJ_button_01.png", 30.f, 0.5f);
        float width = extras->boundingBox().size.width;
        if (width > 0.f) sprite->setScale(width / sprite->getContentSize().width);

        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(GroupListEditorUI::onGroupList)
        );
        button->setID("group-list-button");
        button->setPosition({extrasPos.x - (groupPos.x - extrasPos.x), extrasPos.y});

        auto menu = CCMenu::create();
        menu->setID("group-list-menu");
        menu->setPosition({0.f, 0.f});
        menu->addChild(button);
        this->addChild(menu, 10);
        m_fields->menu = menu;

        return true;
    }

    // hide the button together with the rest of the editor UI
    void showUI(bool show) {
        EditorUI::showUI(show);
        if (m_fields->menu) m_fields->menu->setVisible(show);
    }

    void onGroupList(CCObject*) {
        if (auto popup = GroupListPopup::create(m_editorLayer->getAllObjects())) {
            popup->show();
        }
    }
};
