#include "ApplicationManager.h"
#include "Console.h"

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <thread>

ApplicationManager::ApplicationManager(int frequency, int speed, int length,
                                       char epilepsyMode, int explosionProbability,
                                       int minRadius, int maxRadius)
    : frequency(frequency), speed(speed), length(length), epilepsyMode(epilepsyMode),
      explosionProbability(explosionProbability), minRadius(minRadius), maxRadius(maxRadius)
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void ApplicationManager::run()
{
    Console::clearScreen();

    const int consoleWidth = Console::getWidth();
    const int consoleHeight = Console::getHeight();
    const auto startTime = std::chrono::steady_clock::now();
    int nextSecond = 0;

    while (true)
    {
        auto now = std::chrono::steady_clock::now();
        int currentTimeMs = static_cast<int>(
            std::chrono::duration_cast<std::chrono::milliseconds>(now - startTime).count());

        while (currentTimeMs >= nextSecond)
        {
            generateLines(nextSecond);
            nextSecond += 1000;
        }

        for (auto it = lines.begin(); it != lines.end();)
        {
            Line* line = it->get();

            if (line->tryMove(currentTimeMs))
            {
                line->draw();

                if (!line->isEmpty() && std::rand() % 1000 < explosionProbability)
                {
                    explosions.push_back(std::make_unique<Explosion>(
                        line->getX(), line->getHeadY(), minRadius, maxRadius,
                        consoleWidth, consoleHeight, currentTimeMs));
                    line->shrinkByOne();
                }
            }

            if (isLineFinished(line) || line->isEmpty())
            {
                line->erase();
                it = lines.erase(it);
            }
            else
            {
                ++it;
            }
        }

        for (auto it = explosions.begin(); it != explosions.end();)
        {
            Explosion* explosion = it->get();
            if (explosion->update(currentTimeMs))
                explosion->draw();

            if (explosion->isFinished())
            {
                explosion->erase();
                it = explosions.erase(it);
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
        int y = consoleHeight > 2 ? std::rand() % (consoleHeight - 1) : 0;
        int x = -length;

        lines.push_back(std::make_unique<Line>(
            length, x, y, epilepsyMode, consoleHeight, speed, startTime));
-    }
}

bool ApplicationManager::isLineFinished(const Line* line) const
{
    return line->getX() - line->getLength() >= Console::getWidth();
}
