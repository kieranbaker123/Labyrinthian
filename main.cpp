// main.cpp

#include "projectile.h"
#include "map.h"
#include "raylib.h"
#include "player.h"
#include "config.h"
#include "room.h"
#include "sprites.h"
#include "enemy.h"
#include "clubTroll.h"
#include <vector>
#include <string>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <memory>

int main()
{
    InitWindow(config::screenWidth, config::screenHeight, "Game" );
    LoadSprites();
    bool enemyAttack;
    int i,j;
    char a;
    Map map;
    srand(time(NULL));
    Player player1;
    SetMousePosition( config::screenWidth / 2, config::screenHeight / 2 );
    std::vector<Projectile> projectiles;
    projectiles.reserve(1000);
    std::vector<std::unique_ptr<Enemy>> enemies;
    enemies.reserve(100);
    SetTargetFPS(config::FPS);
    enemies.push_back(std::make_unique<ClubTroll>(100,400));
    enemies.push_back(std::make_unique<ClubTroll>(800,300));
    enemies.push_back(std::make_unique<ClubTroll>(400,200)); 

    while (!WindowShouldClose())
    {
        BeginDrawing();
        a = map.getCurrentRoom()->onExit(player1.xPos() ,player1.yPos());        
        if ( a != '\0' )
        {
            map.changeRoom(a);            
            player1.setx(map.getSpawnX(a, player1.xPos()));
            player1.sety(map.getSpawnY(a, player1.yPos()));
            projectiles.clear();
        }
        if ( IsKeyPressed(KEY_SPACE) && player1.getCD() <= 0 )
            {
            projectiles.push_back( player1.fire());
            }
        player1.playerUpdate(player1.getMove(), map.getCurrentRoom());
        ClearBackground(map.getCurrentRoom()->getColor());
        j = projectiles.size();
        for ( i = 0; i < j; i++ )
        {
            projectiles[i].move();
            if ( projectiles[i].isAlive() == 0 )
            {
                projectiles.erase(projectiles.begin() + i);
                j--;
                i--;
            }
            else
            {
                projectiles[i].draw();
            }
        }
        
        for ( i = 0; i < enemies.size(); i++ )
        {
        Enemy& e = *enemies[i];

            if ( e.shouldAttack(player1.xPos(),player1.yPos()) == 1 )
            {
                e.attack();
            }
            e.move(player1.xPos(),player1.yPos());
            for ( j = 0; j < projectiles.size(); j++ )
            {
                if ( CheckCollisionCircles( e.getPos(), 24, projectiles[j].getPos(), config::arrowWid) )
                {
                    e.takeDamage(projectiles[j].doDamage());
                    projectiles.erase(projectiles.begin() + j);
                    j--;
                }
            }            
            if ( e.continueAttack() )
            {
                player1.isHit(e.getPos(),e.getAttackRange());
            }
            if ( !e.isAlive() )
            {
                enemies.erase(enemies.begin() + i);
                i--;
                continue;
            }
            e.draw();
        }

        map.getCurrentRoom()->drawRoom();
        player1.draw();

        player1.reduceCD();
        EndDrawing();
    }
    
    UnloadSprites();
    CloseWindow();

    return 0;
}


