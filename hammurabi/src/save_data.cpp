#include "save_data.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

#include "game_types.h"

namespace hammurabi {
    namespace {
        std::string Trim(const std::string& value)
        {
            const std::string whitespace = " \t\r\n";
            const std::size_t first = value.find_first_not_of(whitespace);

            if (first == std::string::npos)
            {
                return "";
            }

            const std::size_t last = value.find_last_not_of(whitespace);

            return value.substr(first, last - first + 1);
        }

        std::string GetCurrentTime()
        {
            const std::time_t current_time = std::time(nullptr);
            std::tm local_time = {};
        #if defined(_WIN32)
            localtime_s(&local_time, &current_time);
        #else
            localtime_r(&current_time, &local_time);
        #endif

            std::ostringstream output;
            output << std::put_time(&local_time, "%Y-%m-%d %H:%M:%S");

            return output.str();
        }

    }

    void SaveData::SetString(const std::string& section, const std::string& key, const std::string& value)
    {
        sections_[section][key] = value;
    }

    void SaveData::SetInt(const std::string& section, const std::string& key, const int value)
    {
        SetString(section, key, std::to_string(value));
    }

    void SaveData::SetDouble(const std::string& section, const std::string& key, const double value)
    {
        std::ostringstream output;
        output << std::setprecision(17) << value;
        SetString(section, key, output.str());
    }

    void SaveData::SetBool(const std::string& section, const std::string& key, const bool value)
    {
        SetString(section, key, value ? "1" : "0");
    }

    bool SaveData::GetString(const std::string& section, const std::string& key, std::string* value) const
    {
        const auto section_it = sections_.find(section);

        if (section_it == sections_.end())
        {
            return false;
        }

        const auto value_it = section_it->second.find(key);

        if (value_it == section_it->second.end())
        {
            return false;
        }

        *value = value_it->second;

        return true;
    }

    bool SaveData::GetInt(const std::string& section, const std::string& key, int* value) const
    {
        std::string text;

        if (!GetString(section, key, &text))
        {
            return false;
        }

        std::istringstream input(text);
        int parsed_value = 0;
        char extra_character = '\0';

        if (!(input >> parsed_value) || input >> extra_character)
        {
            return false;
        }

        *value = parsed_value;

        return true;
    }

    bool SaveData::GetDouble(const std::string& section, const std::string& key, double* value) const
    {
        std::string text;

        if (!GetString(section, key, &text))
        {
            return false;
        }

        std::istringstream input(text);
        double parsed_value = 0.0;
        char extra_character = '\0';

        if (!(input >> parsed_value) || input >> extra_character)
        {
            return false;
        }

        *value = parsed_value;

        return true;
    }

    bool SaveData::GetBool(const std::string& section, const std::string& key, bool* value) const
    {
        std::string text;

        if (!GetString(section, key, &text))
        {
            return false;
        }

        if (text == "1")
        {
            *value = true;
            return true;
        }

        if (text == "0")
        {
            *value = false;
            return true;
        }

        return false;
    }

    bool SaveData::ReadFromFile(const std::string& file_name, std::string* error)
    {
        std::ifstream input(file_name);

        if (!input.is_open())
        {
            *error = "Не удалось открыть файл сохранения.";
            return false;
        }

        sections_.clear();
        std::string current_section;
        std::string line;
        int line_number = 0;

        while (std::getline(input, line))
        {
            ++line_number;
            line = Trim(line);

            if (line.empty() || line[0] == '#')
            {
                continue;
            }

            if (line.front() == '[' && line.back() == ']')
            {
                current_section = Trim(line.substr(1, line.size() - 2));

                if (current_section.empty())
                {
                    *error = "Пустое имя секции в файле сохранения.";
                    return false;
                }

                continue;
            }

            const std::size_t separator = line.find('=');

            if (current_section.empty() || separator == std::string::npos)
            {
                std::ostringstream message;
                message << "Некорректная строка в файле сохранения: " << line_number;
                *error = message.str();

                return false;
            }

            const std::string key = Trim(line.substr(0, separator));
            const std::string value = Trim(line.substr(separator + 1));

            if (key.empty())
            {
                *error = "Обнаружен пустой ключ в файле сохранения.";

                return false;
            }

            sections_[current_section][key] = value;
        }

        if (input.bad())
        {
            *error = "Ошибка чтения файла сохранения.";

            return false;
        }

        return true;
    }

    bool SaveData::WriteToFile(const std::string& file_name, std::string* error) const
    {
        std::ofstream output(file_name, std::ios::trunc);

        if (!output.is_open())
        {
            *error = "Не удалось создать файл сохранения.";

            return false;
        }

        for (const auto& section : sections_)
        {
            output << '[' << section.first << "]\n";

            for (const auto& value : section.second)
            {
                output << value.first << '=' << value.second << '\n';
            }

            output << '\n';
        }

        if (!output.good())
        {
            *error = "Ошибка записи файла сохранения.";

            return false;
        }

        return true;
    }

    bool SaveGame(const std::vector<ISaveable*>& modules, std::string* error)
    {
        SaveData data;
        data.SetString("meta", "version", kGameVersion);
        data.SetString("meta", "saved_at", GetCurrentTime());

        for (const ISaveable* module : modules)
        {
            module->Save(&data);
        }

        return data.WriteToFile(kSaveFileName, error);
    }

    bool LoadGame(const std::vector<ISaveable*>& modules, std::string* error)
    {
        SaveData data;

        if (!data.ReadFromFile(kSaveFileName, error))
        {
            return false;
        }

        std::string version;
        std::string saved_at;

        if (!data.GetString("meta", "version", &version)
            || !data.GetString("meta", "saved_at", &saved_at))
        {
            *error = "В сохранении отсутствует версия игры или время сохранения.";

            return false;
        }

        if (version != kGameVersion)
        {
            *error = "Версия сохранения не совпадает с версией игры.";

            return false;
        }

        for (ISaveable* module : modules)
        {
            module->Load(data);
        }

        return true;
    }

    bool SaveFileExists()
    {
        return std::filesystem::exists(kSaveFileName);
    }

}
