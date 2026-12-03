#pragma once

#include "Figure.h"
#include "Character.h"

#include <vector>

class Explosion : public Figure
{
public:
    Explosion(int centerX, int centerY, int minRadius, int maxRadius,
              int consoleWidth, int consoleHeight, int startTime);

    // Возвращает true, если наступил момент отрисовать следующий этап.
    bool update(int currentTimeMs);
    bool isFinished() const;

    void draw() const override;
    void erase() const override;

private:
    struct Particle
    {
        int x;
        int y;
        Character character;

        Particle(int x, int y, Character character)
            : x(x), y(y), character(character) {}
    };

    void createStage();

    int centerX;
    int centerY;
    int radius;
    int consoleWidth;
    int consoleHeight;
    int currentRadius;
    int nextStageTime;
    bool finished;
    std::vector<Particle> particles;
};
