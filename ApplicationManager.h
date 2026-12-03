#pragma once

#include "Line.h"
#include "Explosion.h"

#include <memory>
#include <vector>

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

    std::vector<std::unique_ptr<Line>> lines;
    std::vector<std::unique_ptr<Explosion>> explosions;
};
