#include "Line.h"
#include "Console.h"

#include <cstdlib>

Line::Line(int length, int x, int y, char epilepsyMode, int consoleHeight,
           int speed, int startTime)
    : length(length), x(x), y(y), epilepsyMode(epilepsyMode),
      consoleHeight(consoleHeight), characterRemoved(false),
      removedCharacterX(0), removedCharacterY(0), speed(speed),
      startTime(startTime), nextMoveTime(startTime), started(false)
{
}

bool Line::tryMove(int currentTimeMs)
{
    if (!started)
    {
        if (currentTimeMs >= startTime)
            started = true;
        else
            return false;
    }

    if (currentTimeMs >= nextMoveTime)
    {
        move();
        nextMoveTime += 1000 / speed;
        return true;
    }

    return false;
}

void Line::move()
{
    ++x;
    characterRemoved = false;
    characters.insertAt(0, createCharacter());

    if (static_cast<int>(characters.size()) > length)
    {
        removedCharacterX = x - length;
        removedCharacterY = getCharacterY(removedCharacterX);
        characters.removeAt(characters.size() - 1);
        characterRemoved = true;
    }
}

void Line::shrinkByOne()
{
    if (length <= 0)
        return;

    --length;
    if (!characters.empty())
    {
        int tailX = x - static_cast<int>(characters.size()) + 1;
        int tailY = getCharacterY(tailX);
        if (tailX >= 0 && tailX < Console::getWidth() &&
            tailY >= 0 && tailY < Console::getHeight())
        {
            Console::clearCharacter(tailX, tailY);
        }
        characters.removeAt(characters.size() - 1);
    }
}

int Line::getX() const { return x; }
int Line::getY() const { return y; }
int Line::getHeadY() const { return getCharacterY(x); }
int Line::getLength() const { return length; }

const Character& Line::getNewCharacter() const { return characters.front(); }
int Line::getNewCharacterX() const { return x; }
int Line::getNewCharacterY() const { return getCharacterY(x); }

bool Line::hasRemovedCharacter() const { return characterRemoved; }
int Line::getRemovedCharacterX() const { return removedCharacterX; }
int Line::getRemovedCharacterY() const { return removedCharacterY; }
bool Line::isEmpty() const { return length <= 0; }

void Line::draw() const
{
    if (!characters.empty())
    {
        int characterX = getNewCharacterX();
        int characterY = getNewCharacterY();
        if (characterX >= 0 && characterX < Console::getWidth() &&
            characterY >= 0 && characterY < Console::getHeight())
        {
            Console::setCursorPosition(characterX, characterY);
            Console::writeCharacter(getNewCharacter());
        }
    }

    if (characterRemoved && removedCharacterX >= 0 &&
        removedCharacterX < Console::getWidth() && removedCharacterY >= 0 &&
        removedCharacterY < Console::getHeight())
    {
        Console::clearCharacter(removedCharacterX, removedCharacterY);
    }
}

void Line::erase() const
{
    int firstX = x - static_cast<int>(characters.size()) + 1;
    for (std::size_t index = 0; index < characters.size(); ++index)
    {
        int characterX = firstX + static_cast<int>(index);
        int characterY = getCharacterY(characterX);
        if (characterX >= 0 && characterX < Console::getWidth() &&
            characterY >= 0 && characterY < Console::getHeight())
        {
            Console::clearCharacter(characterX, characterY);
        }
    }
}

Character Line::createCharacter() const
{
    char symbol = static_cast<char>('A' + std::rand() % 26);
    CharacterColor color = CharacterColor::Green;

    if (epilepsyMode == 'Y' || epilepsyMode == 'y')
        color = static_cast<CharacterColor>(std::rand() % 7);

    return Character(symbol, color);
}

int Line::getCharacterY(int characterX) const
{
    int result = y + (characterX % 2);
    if (result >= consoleHeight) result = consoleHeight - 1;
    if (result < 0) result = 0;
    return result;
}
