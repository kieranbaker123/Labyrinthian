// enemy.h

#pragma once

#include "raylib.h"

class Enemy
{
    protected:
        float x;
        float y;
        float hitPoints;
        float speed;
        float angle = 0;
        int attackDmg;
        float attackRange;

        int attackTimer = 0;
        int attackDuration; 
        int attackHitFrame;

        bool alive = true;

    public:
        Enemy(float x, float y, float hitPoints, float speed,
              int attackDmg, float attackRange,
              int attackDuration, int attackHitFrame);

        virtual ~Enemy() = default;

        virtual void draw() = 0;

        void move(int playerx, int playery);
        bool shouldAttack(int playerx, int playery);
        void attack();
        bool continueAttack();

        void takeDamage(int damage);
        void kill();
        bool isAlive();

        Vector2 getPos();
        int getAttackRange();
};
