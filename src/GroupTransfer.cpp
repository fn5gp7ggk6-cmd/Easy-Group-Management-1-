#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

namespace {

// Returns true if the object uses group `from`. Changes it to `to` when apply is true.
bool visit(LevelEditorLayer* editor, GameObject* obj, int from, int to, bool apply) {
    bool hit = false;
    auto swap = [&](auto& field) {
        if (field != from) return;
        if (apply) field = to;
        hit = true;
    };

    // membership: the object is IN the group
    bool member = false;
    if (obj->m_groups) {
        for (auto group : *obj->m_groups) {
            if (group == from) member = true;
        }
    }
    if (member) {
        hit = true;
        if (apply) {
            obj->removeFromGroup(from);
            editor->removeFromGroup(obj, from);
            if (obj->addToGroup(to) == 1) editor->addToGroup(obj, to, false);
        }
    }

    // references: orbs, blocks, portals and triggers that act ON the group
    auto effect = typeinfo_cast<EffectGameObject*>(obj);
    if (!effect) return hit;

    int id = obj->m_objectID;
    bool usesTarget = id != 899 && id != 3619;                      // color, item edit
    if (id == 1006) usesTarget = effect->m_pulseTargetType == 1;    // pulse on a group
    if (id == 1616 && effect->m_targetControlID) usesTarget = false; // stop by control ID
    // edit/stop area triggers may hold an effect ID instead of a group
    if ((id >= 3011 && id <= 3015) || id == 3024) usesTarget = false;

    if (usesTarget) swap(effect->m_targetGroupID);
    if (id != 3619) swap(effect->m_centerGroupID);
    swap(effect->m_rotationTargetID);
    swap(effect->m_targetModCenterID);

    if (auto spawn = typeinfo_cast<SpawnTriggerGameObject*>(obj)) {
        // both sides of a remap are group IDs
        for (auto& remap : spawn->m_remapObjects) {
            swap(remap.m_groupID);
            swap(remap.m_chance);
        }
    }
    if (auto chance = typeinfo_cast<ChanceTriggerGameObject*>(obj)) {
        // advanced random and sequence: m_chance is a weight, not a group
        for (auto& entry : chance->m_chanceObjects) {
            swap(entry.m_groupID);
            swap(entry.m_oldGroupID);
        }
    }
    if (auto gradient = typeinfo_cast<GradientTriggerObject*>(obj)) {
        swap(gradient->m_upBottomLeftID);
        swap(gradient->m_downBottomRightID);
        swap(gradient->m_leftTopLeftID);
        swap(gradient->m_rightTopRightID);
    }
    return hit;
}

int visitAll(LevelEditorLayer* editor, int from, int to, bool apply) {
    int count = 0;
    for (auto obj : CCArrayExt<GameObject*>(editor->getAllObjects())) {
        if (visit(editor, obj, from, to, apply)) ++count;
    }
    return count;
}

void transfer(LevelEditorLayer* editor, int from, int to) {
    int count = visitAll(editor, from, to, true);
    FLAlertLayer::create(
        "Transfer Group",
        fmt::format("Updated {} objects from group {} to {}.", count, from, to),
        "OK"
    )->show();
}

class TransferPopup : public Popup {
protected:
    LevelEditorLayer* m_editor = nullptr;
    TextInput* m_from = nullptr;
    TextInput* m_to = nullptr;

    bool setup(LevelEditorLayer* editor) {
        if (!Popup::init(260.f, 180.f)) return false;
        m_editor = editor;
        this->setTitle("Transfer Group");

        m_from = TextInput::create(90.f, "From");
        m_to = TextInput::create(90.f, "To");
        for (auto input : {m_from, m_to}) {
            input->setCommonFilter(CommonFilter::Uint);
            input->setMaxCharCount(4);
        }
        m_mainLayer->addChildAtPosition(m_from, Anchor::Center, {-60.f, 10.f});
        m_mainLayer->addChildAtPosition(m_to, Anchor::Center, {60.f, 10.f});

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Transfer"), this, menu_selector(TransferPopup::onTransfer)
        );
        m_buttonMenu->addChildAtPosition(button, Anchor::Bottom, {0.f, 35.f});
        return true;
    }

    void onTransfer(CCObject*) {
        int from = utils::numFromString<int>(m_from->getString()).unwrapOr(0);
        int to = utils::numFromString<int>(m_to->getString()).unwrapOr(0);
        if (from < 1 || to < 1 || from == to) {
            FLAlertLayer::create("Transfer Group", "Enter two different groups from 1 to 9999.", "OK")->show();
            return;
        }

        auto editor = m_editor;
        int used = visitAll(editor, to, to, false);
        this->onClose(nullptr);

        if (used == 0) return transfer(editor, from, to);

        createQuickPopup(
            "Group in use",
            fmt::format("Group {} is already used by {} objects. Merging can't be undone.", to, used),
            "Cancel", "Merge",
            [editor, from, to](auto, bool merge) {
                if (merge) transfer(editor, from, to);
            }
        );
    }

public:
    static TransferPopup* create(LevelEditorLayer* editor) {
        auto ret = new TransferPopup();
        if (ret->setup(editor)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

}

class $modify(TransferPauseLayer, EditorPauseLayer) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorPauseLayer::init(layer)) return false;

        auto winSize = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setID("transfer-group-menu"_spr);
        menu->setPosition({winSize.width / 2 + 30.f, winSize.height - 25.f});
        this->addChild(menu, 10);

        auto button = CCMenuItemSpriteExtra::create(
            CircleButtonSprite::create(
                CCLabelBMFont::create("Transfer", "bigFont.fnt"),
                CircleBaseColor::Green,
                CircleBaseSize::Small
            ),
            this,
            menu_selector(TransferPauseLayer::onTransferGroup)
        );
        button->setID("transfer-group-button"_spr);
        menu->addChild(button);
        return true;
    }

    void onTransferGroup(CCObject*) {
        TransferPopup::create(m_editorLayer)->show();
    }
};
