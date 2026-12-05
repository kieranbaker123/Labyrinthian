// clubTroll.cpp

#include "clubTroll.h"
#include "config.h"
#include "sprites.h"

ClubTroll::ClubTroll(float x, float y)
//          x, y, hp, speed, dmg, range, duration, hitFrame
    : Enemy(x, y, 20, 1,     3,   40,    70,       20) {}

void ClubTroll::draw()
{
    Rectangle enemyArea = { x, y, config::clubTrollSize, config::clubTrollSize};
    Rectangle enemyArea2 = { x, y, config::clubTrollSize, config::clubTrollSize};
    Vector2 center = {config::clubTrollSize / 2, config::clubTrollSize / 2};
    if ( attackTimer <= 8 || attackTimer >= 65 || ( attackTimer >= 12 && attackTimer <= 16 ) )
    {
        DrawTexturePro(sprites.clubTroll, { 0, 0, (float)sprites.clubTroll.width, (float)sprites.clubTroll.height }, enemyArea2, center, angle, WHITE );
    }
    else if ( attackTimer <= 22 )
    {
        DrawTexturePro(sprites.clubTrollAttack[3], { 0, 0, (float)sprites.clubTrollAttack[3].width, (float)sprites.clubTrollAttack[3].height }, enemyArea, center, angle, WHITE );
    }
    else if ( attackTimer <= 35 )
    {
        DrawTexturePro(sprites.clubTrollAttack[2], { 0, 0, (float)sprites.clubTrollAttack[2].width, (float)sprites.clubTrollAttack[2].height }, enemyArea, center, angle, WHITE );
    }
    else if ( attackTimer <= 45 )
    {
        DrawTexturePro(sprites.clubTrollAttack[1], { 0, 0, (float)sprites.clubTrollAttack[1].width, (float)sprites.clubTrollAttack[1].height }, enemyArea, center, angle, WHITE );
    }
    else if ( attackTimer <= 60 )
    {
        DrawTexturePro(sprites.clubTrollAttack[0], { 0, 0, (float)sprites.clubTrollAttack[0].width, (float)sprites.clubTrollAttack[0].height }, enemyArea, center, angle, WHITE );
    }
}
