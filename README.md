# Matrix — лабораторная работа №4

Четвёртая лабораторная работа выполнена на основе третьей: сохранены линии, зигзагообразное движение, цветной режим и взрывы. Все коллекции объектов и временных отметок программы переведены на самописные контейнеры.

## Самописные контейнеры

- `List<T>` — абстрактный шаблонный базовый класс.
- `LinkedList<T>` — односвязный список. Используется для символов каждой линии и для линий в `ApplicationManager`.
- `ArrayList<T>` — динамический массив. Используется для временных отметок запуска линий и этапов взрывов в миллисекундах.

## Сборка в MSYS2 MinGW-w64

Открой терминал UCRT64 в папке проекта и выполни:

```bash
g++ -std=c++17 -Wall -Wextra Matrix.cpp ApplicationManager.cpp Line.cpp Explosion.cpp Character.cpp Console.cpp -o Matrix.exe
```

Запуск с параметрами:

```powershell
.\Matrix.exe 3 23 8 Y 50 1 3
```

Запуск с интерактивным вводом:

```powershell
.\Matrix.exe
```

Справка:

```powershell
.\Matrix.exe --help
```

## Файлы

- `List.h`, `LinkedList.h`, `ArrayList.h` — новые шаблонные контейнеры.
- `Line.h/.cpp` — линия, символы которой хранятся в `LinkedList<Character>`.
- `ApplicationManager.h/.cpp` — линии хранятся в `LinkedList<std::unique_ptr<Line>>`.
- `Explosion.h/.cpp` — частицы хранятся в `LinkedList<Particle>`, а этапы анимации используют `ArrayList<int>` для временных отметок.
- `Character.h/.cpp`, `Console.h/.cpp`, `Figure.h`, `Matrix.cpp` — остальные части приложения.


## Использование собственных контейнеров

В проекте для хранения коллекций объектов используются самописные шаблонные контейнеры:

- `LinkedList<Character>` — символы каждой линии;
- `LinkedList<std::unique_ptr<Line>>` — линии в `ApplicationManager`;
- `LinkedList<std::unique_ptr<Explosion>>` — активные взрывы;
- `LinkedList<Particle>` — частицы текущего этапа взрыва;
- `ArrayList<int>` — временные отметки запуска линий и этапов взрыва.

Стандартные контейнеры `std::vector` и `std::deque` в хранении объектов программы не используются. `std::string` и `std::stringstream` остаются в `Matrix.cpp` для обработки текстового пользовательского ввода; они не заменяют контейнеры хранения линий, символов, частиц или временных отметок.
