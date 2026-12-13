#include "flavor.h"

#include <sstream>

namespace hammurabi
{
    namespace
    {
        std::string FormatWheat(const std::string& value)
        {
            std::istringstream input(value);

            double amount = 0.0;
            input >> amount;

            std::ostringstream output;
            output << amount;

            return output.str();
        }
    }

    FlavorData CollectFlavor(const std::vector<IFlavorProvider*>& modules)
    {
        FlavorData data;

        for (const IFlavorProvider* module : modules)
        {
            module->AppendFlavor(&data);
        }

        return data;
    }

    std::vector<std::string> TextFlavorAdapter::ToLines(const FlavorData& data)
    {
        std::vector<std::string> lines;
        lines.emplace_back("Мой повелитель, соизволь поведать тебе:");

        for (const FlavorItem& item : data.items)
        {
            if (item.key == "round")
            {
                lines.push_back("Год " + item.value + " твоего правления.");
            }
            else if (item.key == "deaths" && item.value != "0")
            {
                lines.push_back(item.value + " человек умерли от голода.");
            }
            else if (item.key == "arrivals" && item.value != "0")
            {
                lines.push_back(item.value + " человек прибыли в город.");
            }
            else if (item.key == "plague")
            {
                lines.emplace_back(item.value == "1"
                    ? "Чума уничтожила половину населения."
                    : "В прошлом году чумы не было.");
            }
            else if (item.key == "population")
            {
                lines.push_back("Население города: " + item.value + " человек.");
            }
            else if (item.key == "harvest")
            {
                lines.push_back("Собрано пшеницы: " + item.value + " бушелей.");
            }
            else if (item.key == "yield")
            {
                lines.push_back("Урожайность: " + item.value + " бушелей с акра.");
            }
            else if (item.key == "rats")
            {
                lines.push_back("Крысы съели " + item.value + " бушелей пшеницы.");
            }
            else if (item.key == "wheat")
            {
                lines.push_back("В амбарах осталось " + FormatWheat(item.value) + " бушелей пшеницы.");
            }
            else if (item.key == "acres")
            {
                lines.push_back("Город занимает " + item.value + " акров земли.");
            }
            else if (item.key == "price")
            {
                lines.push_back("Цена одного акра земли: " + item.value + " бушелей.");
            }
        }

        return lines;
    }

}
