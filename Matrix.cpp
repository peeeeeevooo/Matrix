#include <iostream>
#include <sstream>
#include <string>

#include "ApplicationManager.h"

bool parseInteger(const std::string& input, int& value)
{
    std::stringstream stream(input);
    std::string extra;
    if (!(stream >> value)) return false;
    if (stream >> extra) return false;
    return true;
}

bool parseEpilepsyMode(const std::string& input, char& mode)
{
    if (input.length() != 1) return false;
    char value = input[0];
    if (value == 'Y' || value == 'y' || value == 'N' || value == 'n')
    {
        mode = value;
        return true;
    }
    return false;
}

int readInteger(const std::string& prompt, int minValue, int maxValue)
{
    std::string input;
    int value;
    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, input);
        if (parseInteger(input, value) && value >= minValue && value <= maxValue)
            return value;
        std::cout << "Invalid value. Enter a number from " << minValue
                  << " to " << maxValue << ".\n";
    }
}

int main(int argc, char* argv[])
{
    int frequency, speed, length;
    int explosionProbability, minRadius, maxRadius;
    char epilepsyMode;

    if (argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "/?"))
    {
        std::cout << "Matrix - Laboratory Work #4: Custom containers\n\n"
                  << "Usage:\n"
                  << "  Matrix.exe [frequency] [speed] [length] [Y/N] [probability] [minRadius] [maxRadius]\n\n"
                  << "Parameters:\n"
                  << "  frequency    - 1..30 lines per second\n"
                  << "  speed        - 1..30 characters per second\n"
                  << "  length       - 1..30 characters\n"
                  << "  Y/N          - epilepsy mode\n"
                  << "  probability  - 1..1000 (per line movement step)\n"
                  << "  minRadius    - 1..10\n"
                  << "  maxRadius    - minRadius..10\n\n"
                  << "Example:\n"
                  << "  Matrix.exe 3 23 8 Y 50 1 3\n";
        return 0;
    }

    if (argc == 8)
    {
        std::string modeInput = argv[4];
        if (!parseInteger(argv[1], frequency) || frequency < 1 || frequency > 30 ||
            !parseInteger(argv[2], speed) || speed < 1 || speed > 30 ||
            !parseInteger(argv[3], length) || length < 1 || length > 30 ||
            !parseEpilepsyMode(modeInput, epilepsyMode) ||
            !parseInteger(argv[5], explosionProbability) || explosionProbability < 1 || explosionProbability > 1000 ||
            !parseInteger(argv[6], minRadius) || minRadius < 1 || minRadius > 10 ||
            !parseInteger(argv[7], maxRadius) || maxRadius < minRadius || maxRadius > 10)
        {
            std::cout << "Error: invalid parameters. Use Matrix.exe --help for details.\n";
            return 1;
        }
    }
    else if (argc == 1)
    {
        frequency = readInteger("Enter line frequency (1-30): ", 1, 30);
        speed = readInteger("Enter line speed (1-30): ", 1, 30);
        length = readInteger("Enter line length (1-30): ", 1, 30);

        std::string input;
        while (true)
        {
            std::cout << "Epilepsy mode (Y/N): ";
            std::getline(std::cin, input);
            if (parseEpilepsyMode(input, epilepsyMode)) break;
            std::cout << "Invalid mode. Please enter Y or N.\n";
        }

        explosionProbability = readInteger("Enter explosion probability (1-1000): ", 1, 1000);
        minRadius = readInteger("Enter minimum explosion radius (1-10): ", 1, 10);
        maxRadius = readInteger("Enter maximum explosion radius (not less than minimum): ", minRadius, 10);
    }
    else
    {
        std::cout << "Error: invalid number of parameters. Use Matrix.exe --help.\n";
        return 1;
    }

    ApplicationManager applicationManager(frequency, speed, length, epilepsyMode,
                                          explosionProbability, minRadius, maxRadius);
    applicationManager.run();
    return 0;
}
