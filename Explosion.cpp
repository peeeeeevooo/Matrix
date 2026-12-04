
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
    // Если взрыв уже закончился или ещё не настало время
    // следующего этапа, ничего не делаем.
    if (finished || currentTimeMs < nextStageTime)
        return false;

    // Стираем предыдущий этап взрыва.
    erase();

    // Увеличиваем радиус на единицу.
    ++currentRadius;

    // Если достигли выбранного радиуса и вышли за его пределы,
    // завершаем взрыв.
    if (currentRadius > radius)
    {
        finished = true;
        particles.clear();
        return true;
    }

    // Создаём новый этап взрыва.
    createStage();

    // Следующий этап будет через 500 миллисекунд.
    nextStageTime += 500;

    return true;
}

bool Explosion::isFinished() const
{
    return finished;
}

void Explosion::draw() const
{
    // Перебираем частицы через индекс,
    // так как у самописного LinkedList нет итераторов.
    for (std::size_t index = 0; index < particles.size(); ++index)
    {
        const Particle& particle = particles.get(index);

        // Проверяем, что координаты находятся внутри консоли.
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
    // Стираем все частицы предыдущего этапа.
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
    // Удаляем частицы предыдущего этапа.
    particles.clear();

    // Строим границу ромба.
    //
    // currentRadius определяет размер ромба.
    // Условие abs(x) + abs(y) == currentRadius
    // оставляет только точки на его границе.

    for (int y = -currentRadius; y <= currentRadius; ++y)
    {
        for (int x = -currentRadius; x <= currentRadius; ++x)
        {
            if (std::abs(x) + std::abs(y) == currentRadius)
            {
                // Переводим координаты относительно центра
                // взрыва в координаты консоли.
                int particleX = centerX + x;
                int particleY = centerY + y;

                // Генерируем случайный символ.
                char symbol = static_cast<char>(
                    33 + std::rand() % 94
                );

                // Генерируем случайный цвет.
                CharacterColor color =
                    static_cast<CharacterColor>(std::rand() % 7);

                // Добавляем частицу в самописный LinkedList.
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
