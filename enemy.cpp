// enemy.cpp

#include "enemy.h"
#include "config.h"
#include "raylib.h"
#include <cmath>

Enemy::Enemy(float _x, float _y, float _hitPoints, float _speed,
             int _attackDmg, float _attackRange,
             int _attackDuration, int _attackHitFrame)
    : x(_x), y(_y),
      hitPoints(_hitPoints),
      speed(_speed),
      attackDmg(_attackDmg),
      attackRange(_attackRange),
      attackDuration(_attackDuration),
      attackHitFrame(_attackHitFrame)
{
}

void Enemy::move(int playerx, int playery)
{
    if ( attackTimer <= 0 )
    {
        float xDiff = playerx - x;
        float yDiff = playery - y;

        angle = std::atan2(yDiff, xDiff) * 180.0 / M_PI - 90;
        float distance = std::sqrt( xDiff * xDiff + yDiff * yDiff );
        if ( distance < 0.001f ) return;   // avoid divide by zero

        x += xDiff / distance * speed * config::scalingFactor;
        y += yDiff / distance * speed * config::scalingFactor;
    }
}

bool Enemy::shouldAttack(int playerx, int playery)
{
    return CheckCollisionCircles({(float)playerx, (float)playery}, config::playerSize,
                                 {x, y}, attackRange * 0.75);
}

void Enemy::attack()
{
    if ( attackTimer <= 0 )
    {
        attackTimer = attackDuration;
    }
}

bool Enemy::continueAttack()
{
    if ( attackTimer <= 0 ) return false;
    --attackTimer;
    return attackTimer == attackHitFrame;
}

void Enemy::takeDamage(int damage)
{
    hitPoints -= damage;
    if ( hitPoints <= 0 )
    {
        kill();
    }
}

Vector2 Enemy::getPos()
{
    return {x, y};
}

int Enemy::getAttackRange()
{
    return attackRange;
}

void Enemy::kill()
{
    alive = false;
}

bool Enemy::isAlive()
{
    return alive;
}

