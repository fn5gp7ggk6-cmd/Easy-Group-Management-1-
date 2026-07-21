#pragma once

#include <array>
#include <cstddef>
#include "../../Utils/TriggerObjectIDs.hpp"

namespace label_indexes {
    constexpr auto MOVE = std::to_array<size_t>({12, 13, 26});
    constexpr auto STOP = std::to_array<size_t>({4});
    constexpr auto PULSE = std::to_array<size_t>({2});
    constexpr auto ALPHA = std::to_array<size_t>({1});
    constexpr auto TOGGLE = std::to_array<size_t>({1});
    constexpr auto SPAWN = std::to_array<size_t>({1});
    constexpr auto ROTATE = std::to_array<size_t>({18, 19, 6});
    constexpr auto SCALE = std::to_array<size_t>({12, 13});
    constexpr auto FOLLOW = std::to_array<size_t>({7, 8});

    constexpr auto ANIMATE = std::to_array<size_t>({1});

    constexpr auto KEYFRAME = std::to_array<size_t>({4, 5, 6});
    constexpr auto KEYFRAME_ = std::to_array<size_t>({2});

    constexpr auto FOLLOW_PY = std::to_array<size_t>({7});
    constexpr auto ADV_FOLLOW = std::to_array<size_t>({4, 5});
    constexpr auto EDIT_ADV_FOLLOW = std::to_array<size_t>({4});
    constexpr auto RE_ADV_FOLLOW = std::to_array<size_t>({4, 5});

    constexpr auto AREA_MOVE = std::to_array<size_t>({22, 23});
    constexpr auto AREA_ROTATE = std::to_array<size_t>({13, 14});
    constexpr auto AREA_SCALE = std::to_array<size_t>({15, 16});
    constexpr auto AREA_ALPHA = std::to_array<size_t>({13, 14});
    constexpr auto AREA_TINT = std::to_array<size_t>({16, 17});

    constexpr auto EDIT_AREA_MOVE = std::to_array<size_t>({16});
    constexpr auto EDIT_AREA_ROTATE = std::to_array<size_t>({16});
    constexpr auto EDIT_AREA_SCALE = std::to_array<size_t>({16});
    constexpr auto EDIT_AREA_ALPHA = std::to_array<size_t>({16});
    constexpr auto EDIT_AREA_TINT = std::to_array<size_t>({16});

    //constexpr auto TOUCH = std::to_array<size_t>({});

    constexpr auto COUNT = std::to_array<size_t>({3});
    constexpr auto INS_COUNT = std::to_array<size_t>({3});

    constexpr auto TIME = std::to_array<size_t>({9});
    constexpr auto TIME_EVENT = std::to_array<size_t>({5});
    
    constexpr auto ITEM_COMPARE = std::to_array<size_t>({18, 19});

    constexpr auto RANDOM = std::to_array<size_t>({1, 2});
    constexpr auto ADV_RANDOM = std::to_array<size_t>({0});

    constexpr auto SEQUENCE = std::to_array<size_t>({1});

    constexpr auto SPAWN_PARTICLE = std::to_array<size_t>({4, 5});

    constexpr auto RESET = std::to_array<size_t>({4});

    constexpr auto STATIC = std::to_array<size_t>({6});
    constexpr auto EDGE = std::to_array<size_t>({1});

    constexpr auto EVENT = std::to_array<size_t>({4});

    constexpr auto UI = std::to_array<size_t>({1, 2});
    constexpr auto LINK_VISIBLE = std::to_array<size_t>({1});

    constexpr auto COLLISION = std::to_array<size_t>({3});
    constexpr auto INS_COLLISION = std::to_array<size_t>({3, 4});

    constexpr auto ON_DEATH = std::to_array<size_t>({1});
    constexpr auto END = std::to_array<size_t>({4, 5});

    constexpr auto GRADIENT = std::to_array<size_t>({5, 6, 7, 8});

    constexpr auto TELEPORT = std::to_array<size_t>({1});

    constexpr auto SHOCK_WAVE = std::to_array<size_t>({18});
    constexpr auto SHOCK_LINE = std::to_array<size_t>({20});
    constexpr auto LENS_CIRCLE = std::to_array<size_t>({10});
    constexpr auto RADIAL_BLUR = std::to_array<size_t>({13});
    constexpr auto MOTION_BLUR = std::to_array<size_t>({14});
    constexpr auto BULGE = std::to_array<size_t>({11});
    constexpr auto PINCH = std::to_array<size_t>({15});

    constexpr std::span<const size_t> getLabelIndexes(size_t objectID) {
        switch (objectID) {
            case trigger_object_id::MOVE: return label_indexes::MOVE;
            case trigger_object_id::STOP: return label_indexes::STOP;
            case trigger_object_id::PULSE: return label_indexes::PULSE;
            case trigger_object_id::ALPHA: return label_indexes::ALPHA;
            case trigger_object_id::TOGGLE: return label_indexes::TOGGLE;
            case trigger_object_id::SPAWN: return label_indexes::SPAWN;
            case trigger_object_id::ROTATE: return label_indexes::ROTATE;
            case trigger_object_id::SCALE: return label_indexes::SCALE;
            case trigger_object_id::FOLLOW: return label_indexes::FOLLOW;

            case trigger_object_id::ANIMATE: return label_indexes::ANIMATE;

            case trigger_object_id::KEYFRAME: return label_indexes::KEYFRAME;
            case trigger_object_id::KEYFRAME_: return label_indexes::KEYFRAME_;

            case trigger_object_id::FOLLOW_PY: return label_indexes::FOLLOW_PY;
            case trigger_object_id::ADV_FOLLOW: return label_indexes::ADV_FOLLOW;
            case trigger_object_id::EDIT_ADV_FOLLOW: return label_indexes::EDIT_ADV_FOLLOW;
            case trigger_object_id::RE_ADV_FOLLOW: return label_indexes::RE_ADV_FOLLOW;

            case trigger_object_id::AREA_MOVE: return label_indexes::AREA_MOVE;
            case trigger_object_id::AREA_ROTATE: return label_indexes::AREA_ROTATE;
            case trigger_object_id::AREA_SCALE: return label_indexes::AREA_SCALE;
            case trigger_object_id::AREA_ALPHA: return label_indexes::AREA_ALPHA;
            case trigger_object_id::AREA_TINT: return label_indexes::AREA_TINT;

            case trigger_object_id::EDIT_AREA_MOVE: return label_indexes::EDIT_AREA_MOVE;
            case trigger_object_id::EDIT_AREA_ROTATE: return label_indexes::EDIT_AREA_ROTATE;
            case trigger_object_id::EDIT_AREA_SCALE: return label_indexes::EDIT_AREA_SCALE;
            case trigger_object_id::EDIT_AREA_ALPHA: return label_indexes::EDIT_AREA_ALPHA;
            case trigger_object_id::EDIT_AREA_TINT: return label_indexes::EDIT_AREA_TINT;

            //case trigger_object_id::TOUCH: return label_indexes::TOUCH;

            case trigger_object_id::COUNT: return label_indexes::COUNT;
            case trigger_object_id::INS_COUNT: return label_indexes::INS_COUNT;

            case trigger_object_id::TIME: return label_indexes::TIME;
            case trigger_object_id::TIME_EVENT: return label_indexes::TIME_EVENT;

            case trigger_object_id::ITEM_COMPARE: return label_indexes::ITEM_COMPARE;

            case trigger_object_id::RANDOM: return label_indexes::RANDOM;
            case trigger_object_id::ADV_RANDOM: return label_indexes::ADV_RANDOM;

            case trigger_object_id::SEQUENCE: return label_indexes::SEQUENCE;

            case trigger_object_id::SPAWN_PARTICLE: return label_indexes::SPAWN_PARTICLE;

            case trigger_object_id::RESET: return label_indexes::RESET;

            case trigger_object_id::STATIC: return label_indexes::STATIC;
            case trigger_object_id::EDGE: return label_indexes::EDGE;

            case trigger_object_id::EVENT: return label_indexes::EVENT;

            case trigger_object_id::UI: return label_indexes::UI;
            case trigger_object_id::LINK_VISIBLE: return label_indexes::LINK_VISIBLE;

            case trigger_object_id::COLLISION: return label_indexes::COLLISION;
            case trigger_object_id::INS_COLLISION: return label_indexes::INS_COLLISION;

            case trigger_object_id::ON_DEATH: return label_indexes::ON_DEATH;
            case trigger_object_id::END: return label_indexes::END;

            case trigger_object_id::GRADIENT: return label_indexes::GRADIENT;

            case trigger_object_id::TELEPORT: return label_indexes::TELEPORT;

            case trigger_object_id::SHOCK_WAVE: return label_indexes::SHOCK_WAVE;
            case trigger_object_id::SHOCK_LINE: return label_indexes::SHOCK_LINE;
            case trigger_object_id::LENS_CIRCLE: return label_indexes::LENS_CIRCLE;
            case trigger_object_id::RADIAL_BLUR: return label_indexes::RADIAL_BLUR;
            case trigger_object_id::MOTION_BLUR: return label_indexes::MOTION_BLUR;
            case trigger_object_id::BULGE: return label_indexes::BULGE;
            case trigger_object_id::PINCH: return label_indexes::PINCH;
            
            default: return {};
        }
    }
}