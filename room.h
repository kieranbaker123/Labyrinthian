// room.h

#pragma once

#include"raylib.h"

class Room
{
    private:

    bool exitNorth;
    bool exitSouth;
    bool exitEast;
    bool exitWest;
    Color color = WHITE;
    
    public:

    Room(bool north, bool south, bool east, bool west, int numberEnemy);
    
    void randColor();
    Color getColor();
    
    bool canMove(float x, float y, int size);    
    
    bool hasExitNorth();
    bool hasExitSouth();
    bool hasExitEast();
    bool hasExitWest();

    void drawRoom();
    char onExit(int,int);
};
