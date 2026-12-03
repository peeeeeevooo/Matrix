#include "ApplicationManager.h"
#include "Console.h"

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <thread>

ApplicationManager::ApplicationManager(int frequency, int speed, int length, char epilepsyMode)
    : frequency(frequency),
      speed(speed),
      length(length),
      epilepsyMode(epilepsyMode)
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void ApplicationManager::run()
{
    Console::clearScreen();

    auto startTime = std::chrono::steady_clock::now();
    int nextSecond = 0;

    while (true)
    {
        auto now = std::chrono::steady_clock::now();
        int currentTimeMs = static_cast<int>(std::chrono::duration_cast<std::chrono::milliseconds>(now - startTime).count());

        while (currentTimeMs >= nextSecond)
        {
            generateLines(nextSecond);
            nextSecond += 1000;
        }

        for (auto it = lines.begin(); it != lines.end(); )
        {
            Line* line = it->get();

            if (line->tryMove(currentTimeMs))
            {
                renderNewCharacter(line);
                clearRemovedCharacter(line);
            }

            if (isLineFinished(line))
            {
                it = lines.erase(it);
            }
            else
            {
                ++it;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void ApplicationManager::generateLines(int secondStart)
{
    int consoleHeight = Console::getHeight();

    for (int i = 0; i < frequency; ++i)
    {
        int offset = std::rand() % 1000;      
        int startTime = secondStart + offset;

        int y = 0;
        if (consoleHeight > 2)
        {
            y = std::rand() % (consoleHeight - 1);
        }

        int x = -length;                      

        lines.push_back(std::make_unique<Line>(
            length, x, y, epilepsyMode, consoleHeight, speed, startTime
        ));
    }
}

void ApplicationManager::renderNewCharacter(Line* line)
{
    int x = line->getNewCharacterX();
    int y = line->getNewCharacterY();
    int width = Console::getWidth();
    int height = Console::getHeight();

    if (x >= 0 && x < width && y >= 0 && y < height)
    {
        Console::setCursorPosition(x, y);
        Console::writeCharacter(line->getNewCharacter());
    }
}

void ApplicationManager::clearRemovedCharacter(Line* line)
{
    if (!line->hasRemovedCharacter()) return;

    int x = line->getRemovedCharacterX();
    int y = line->getRemovedCharacterY();
    int width = Console::getWidth();
    int height = Console::getHeight();

    if (x >= 0 && x < width && y >= 0 && y < height)
    {
        Console::clearCharacter(x, y);
    }
}

bool ApplicationManager::isLineFinished(const Line* line) const
{
    return line->getX() - length >= Console::getWidth();
}