#pragma once

namespace SnakeData 
{
    enum EMoveDirection : uint16_t {
        UP,
        DOWN,
        LEFT,
        RIGHT,
        DEFAULT
    };

    struct BodyCoords
    {
        int x = 0;
        int y = 0;
    };
}