#pragma once

#include "Line.h"
#include "Explosion.h"
#include "LinkedList.h"

#include <memory>

class ApplicationManager
{
public:
    ApplicationManager(int frequency, int speed, int length, char epilepsyMode,
                       int explosionProbability, int minRadius, int maxRadius);
    void run();

private:
    void generateLines(int secondStart);
    bool isLineFinished(const Line* line) const;

    int frequency;
    int speed;
    int length;
    char epilepsyMode;
    int explosionProbability;
    int minRadius;
    int maxRadius;

    LinkedList<std::unique_ptr<Line>> lines;
    LinkedList<std::unique_ptr<Explosion>> explosions;
};
