#pragma once

#include <cstddef>

// only triggers that have a target group id

namespace trigger_object_id {
    constexpr size_t MOVE = 901;
    constexpr size_t STOP = 1616;
    constexpr size_t PULSE = 1006;
    constexpr size_t ALPHA = 1007;
    constexpr size_t TOGGLE = 1049;
    constexpr size_t SPAWN = 1268;
    constexpr size_t ROTATE = 1346;
    constexpr size_t SCALE = 2067;
    constexpr size_t FOLLOW = 1347;

    constexpr size_t ANIMATE = 1585;

    constexpr size_t KEYFRAME = 3033;
    constexpr size_t KEYFRAME_ = 3032;

    constexpr size_t FOLLOW_PY = 1814;
    constexpr size_t ADV_FOLLOW = 3016;
    constexpr size_t EDIT_ADV_FOLLOW = 3660;
    constexpr size_t RE_ADV_FOLLOW = 3661;

    constexpr size_t AREA_MOVE = 3006;
    constexpr size_t AREA_ROTATE = 3007;
    constexpr size_t AREA_SCALE = 3008;
    constexpr size_t AREA_ALPHA = 3009;
    constexpr size_t AREA_TINT = 3010;

    constexpr size_t EDIT_AREA_MOVE = 3011;
    constexpr size_t EDIT_AREA_ROTATE = 3012;
    constexpr size_t EDIT_AREA_SCALE = 3013;
    constexpr size_t EDIT_AREA_ALPHA = 3014;
    constexpr size_t EDIT_AREA_TINT = 3015;

    constexpr size_t TOUCH = 1595;

    constexpr size_t COUNT = 1611;
    constexpr size_t INS_COUNT = 1811;

    constexpr size_t TIME = 3614;
    constexpr size_t TIME_EVENT = 3615;
    
    constexpr size_t ITEM_COMPARE = 3620;

    constexpr size_t RANDOM = 1912;
    constexpr size_t ADV_RANDOM = 2068;

    constexpr size_t SEQUENCE = 3607;

    constexpr size_t SPAWN_PARTICLE = 3608;

    constexpr size_t RESET = 3618;

    constexpr size_t STATIC = 1914;
    constexpr size_t EDGE = 2062;

    constexpr size_t EVENT = 3604;

    constexpr size_t UI = 3613;
    constexpr size_t LINK_VISIBLE = 3662;

    constexpr size_t COLLISION = 1815;
    constexpr size_t INS_COLLISION = 3609;

    constexpr size_t ON_DEATH = 1812;
    constexpr size_t END = 3600;

    constexpr size_t GRADIENT = 2903;

    constexpr size_t TELEPORT = 3022;

    constexpr size_t SHOCK_WAVE = 2905;
    constexpr size_t SHOCK_LINE = 2907;
    constexpr size_t LENS_CIRCLE = 2913;
    constexpr size_t RADIAL_BLUR = 2914;
    constexpr size_t MOTION_BLUR = 2915;
    constexpr size_t BULGE = 2916;
    constexpr size_t PINCH = 2917;
}