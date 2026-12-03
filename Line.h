#pragma once

#include "Figure.h"
#include "Character.h"
#include "LinkedList.h"

class Line : public Figure
{
public:
    Line(int length, int x, int y, char epilepsyMode, int consoleHeight,
         int speed, int startTime);

    bool tryMove(int currentTimeMs);
    void shrinkByOne();

    int getX() const;
    int getY() const;
    int getHeadY() const;
    int getLength() const;

    const Character& getNewCharacter() const;
    int getNewCharacterX() const;
    int getNewCharacterY() const;

    bool hasRemovedCharacter() const;
    int getRemovedCharacterX() const;
    int getRemovedCharacterY() const;

    bool isEmpty() const;
    void draw() const override;
    void erase() const override;

private:
    void move();
    Character createCharacter() const;
    int getCharacterY(int x) const;

    int length;
    int x;
    int y;
    char epilepsyMode;
    int consoleHeight;
    LinkedList<Character> characters;

    bool characterRemoved;
    int removedCharacterX;
    int removedCharacterY;

    int speed;
    int startTime;
    int nextMoveTime;
    bool started;
};
