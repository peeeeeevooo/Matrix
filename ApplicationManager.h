#pragma once

#include <memory>
#include <vector>
#include "Line.h"

class ApplicationManager
{
public:
    ApplicationManager(int frequency, int speed, int length, char epilepsyMode);

    void run();

private:
    void generateLines(int secondStart);
    void renderNewCharacter(Line* line);
    void clearRemovedCharacter(Line* line);
    bool isLineFinished(const Line* line) const;

    int frequency;
    int speed;
    int length;
    char epilepsyMode;

    std::vector<std::unique_ptr<Line>> lines;
};