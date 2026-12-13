#include "console_io.h"

#include <iostream>
#include <sstream>

namespace hammurabi
{

    bool ConsoleIo::ReadString(const std::string& prompt, std::string* value)
    {
        Write(prompt);

        return static_cast<bool>(std::getline(std::cin, *value));
    }

    bool ConsoleIo::ReadInt(const std::string& prompt, int min_value, int max_value, int* value)
    {
        while (true)
        {
            std::string line;

            if (!ReadString(prompt, &line))
            {
                return false;
            }

            std::istringstream input(line);
            int entered_value = 0;
            char extra_character = '\0';

            if (!(input >> entered_value) || input >> extra_character)
            {
                WriteLine("Введите целое число.");
                continue;
            }

            if (entered_value < min_value || entered_value > max_value)
            {
                std::ostringstream message;
                message << "Введите число от " << min_value << " до " << max_value
                                << ".";
                WriteLine(message.str());

                continue;
            }

            *value = entered_value;

            return true;
        }
    }

    bool ConsoleIo::ReadBool(const std::string& prompt, bool* value)
    {
        while (true)
        {
            std::string line;

            if (!ReadString(prompt, &line))
            {
                return false;
            }

            if (line.size() == 1)
            {
                const char answer = static_cast<char>(std::tolower(static_cast<unsigned char>(line[0])));

                if (answer == 'y')
                {
                    *value = true;

                    return true;
                }

                if (answer == 'n')
                {
                    *value = false;

                    return true;
                }
            }

            WriteLine("Введите y или n.");
        }
    }

    void ConsoleIo::WriteLine(const std::string& text)
    {
        std::cout << text << '\n';
    }

    void ConsoleIo::Write(const std::string& text)
    {
        std::cout << text;
    }

}
