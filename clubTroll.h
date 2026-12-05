// clubtroll.h

#pragma once

#include "enemy.h"

class ClubTroll : public Enemy
{
    public:
        ClubTroll(float x, float y);

        void draw() override;
};
