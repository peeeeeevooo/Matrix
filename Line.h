#pragma once

#include <deque>
#include "Character.h"

class Line
{
public:
    Line(
        int length,
        int x,
        int y,
        char epilepsyMode,
        int consoleHeight,
        int speed,
        int startTime
    );

    bool tryMove(int currentTimeMs);

    int getX() const;
    int getY() const;

    const Character& getNewCharacter() const;
    int getNewCharacterX() const;
    int getNewCharacterY() const;

    bool hasRemovedCharacter() const;
    int getRemovedCharacterX() const;
    int getRemovedCharacterY() const;

private:
    void move();
    Character createCharacter() const;
    int getCharacterY(int x) const;

    int length;
    int x;
    int y;

    char epilepsyMode;
    int consoleHeight;

    std::deque<Character> characters;

    bool characterRemoved;
    int removedCharacterX;
    int removedCharacterY;

    int speed;    
    int startTime;    
    int nextMoveTime;  
    bool started;       
};