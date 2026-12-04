
#include "Explosion.h"
#include "Console.h"

#include <cstdlib>

Explosion::Explosion(int centerX, int centerY, int minRadius, int maxRadius,
                     int consoleWidth, int consoleHeight, int startTime)
    : centerX(centerX),
      centerY(centerY),
      radius(minRadius + std::rand() % (maxRadius - minRadius + 1)),
      consoleWidth(consoleWidth),
      consoleHeight(consoleHeight),
      currentRadius(0),
      nextStageTime(startTime),
      finished(false)
{
}

bool Explosion::update(int currentTimeMs)
{

    if (finished || currentTimeMs < nextStageTime)
        return false;


    erase();


    ++currentRadius;


    if (currentRadius > radius)
    {
        finished = true;
        particles.clear();
        return true;
    }

   
    createStage();

    nextStageTime += 500;

    return true;
}

bool Explosion::isFinished() const
{
    return finished;
}

void Explosion::draw() const
{

    for (std::size_t index = 0; index < particles.size(); ++index)
    {
        const Particle& particle = particles.get(index);

  
        if (particle.x >= 0 && particle.x < consoleWidth &&
            particle.y >= 0 && particle.y < consoleHeight)
        {
            Console::setCursorPosition(particle.x, particle.y);
            Console::writeCharacter(particle.character);
        }
    }
}

void Explosion::erase() const
{
  
    for (std::size_t index = 0; index < particles.size(); ++index)
    {
        const Particle& particle = particles.get(index);

        if (particle.x >= 0 && particle.x < consoleWidth &&
            particle.y >= 0 && particle.y < consoleHeight)
        {
            Console::clearCharacter(particle.x, particle.y);
        }
    }
}

void Explosion::createStage()
{

    particles.clear();



    for (int y = -currentRadius; y <= currentRadius; ++y)
    {
        for (int x = -currentRadius; x <= currentRadius; ++x)
        {
            if (std::abs(x) + std::abs(y) == currentRadius)
            {
            
                int particleX = centerX + x;
                int particleY = centerY + y;

              
                char symbol = static_cast<char>(
                    33 + std::rand() % 94
                );

               
                CharacterColor color =
                    static_cast<CharacterColor>(std::rand() % 7);

               
                particles.addBack(
                    Particle(
                        particleX,
                        particleY,
                        Character(symbol, color)
                    )
                );
            }
        }
    }
}
