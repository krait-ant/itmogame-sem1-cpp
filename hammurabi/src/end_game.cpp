#include "end_game.h"

#include <iomanip>
#include <sstream>

namespace hammurabi
{

    double CalculateAverageDeathPercent(const std::vector<RoundSnapshot>& rounds)
    {
        double total_percent = 0.0;
        int rounds_with_population = 0;

        for (const RoundSnapshot& round : rounds)
        {
            if (round.population_before <= 0)
            {
                continue;
            }

            total_percent += 100.0 * round.population.deaths_last_year / round.population_before;
            ++rounds_with_population;
        }

        if (rounds_with_population == 0)
        {
            return 0.0;
        }

        return total_percent / rounds_with_population;
    }

    double CalculateLandPerPerson(const int acres, const int population)
    {
        if (population <= 0)
        {
            return 0.0;
        }

        return static_cast<double>(acres) / population;
    }

    std::string GetFinalGrade(const double average_death_percent, const double land_per_person)
    {
        if (average_death_percent > 33.0 && land_per_person < 7.0)
        {
            return "Плохо. Народ устроил бунт и изгнал вас из города.";
        }

        if (average_death_percent > 10.0 && land_per_person < 9.0)
        {
            return "Удовлетворительно. Народ больше не желает видеть вас правителем.";
        }

        if (average_death_percent > 3.0 && land_per_person < 10.0)
        {
            return "Хорошо. Многие хотели бы увидеть вас во главе города снова.";
        }

        return "Отлично! Фантастика: вы прекрасно справились с управлением.";
    }

    void ShowEndGame(
        const ConsoleIo& io,
        const GameHistory& history,
        const PopulationStatus& population,
        const LandStatus& land,
        bool completed_ten_rounds)
    {
        const std::vector<RoundSnapshot>& rounds = history.GetRounds();
        io.WriteLine("");

        if (completed_ten_rounds)
        {
            io.WriteLine("Вы успешно завершили 10 лет правления.");
        }
        else
        {
            io.WriteLine("Поражение.");

            if (!population.game_over_reason.empty())
            {
                io.WriteLine(population.game_over_reason);
            }
        }

        const double average_death_percent = CalculateAverageDeathPercent(rounds);
        const double land_per_person = CalculateLandPerPerson(land.acres, population.population);

        io.WriteLine("");
        io.WriteLine("Итоговая статистика:");
        std::ostringstream statistics;
        statistics << std::fixed << std::setprecision(1)
            << "Средний процент умерших от голода за год: " << average_death_percent << "%";
        io.WriteLine(statistics.str());

        std::ostringstream land_statistics;
        land_statistics << std::fixed << std::setprecision(2) << "Акров земли на одного жителя: " << land_per_person;
        io.WriteLine(land_statistics.str());

        if (completed_ten_rounds)
        {
            io.WriteLine(GetFinalGrade(average_death_percent, land_per_person));
        }

        io.WriteLine("");
        io.WriteLine("История правления:");

        for (const RoundSnapshot& round : rounds)
        {
            std::ostringstream line;
            line << std::fixed << std::setprecision(1)
                     << "Год " << round.round_number
                     << ": население " << round.population.population
                     << ", умерло от голода " << round.population.deaths_last_year
                     << ", прибыло " << round.population.arrivals_last_year
                     << ", чума " << (round.population.plague_occurred ? "да" : "нет")
                     << ", земля " << round.land.acres << " акров"
                     << ", цена акра " << round.land.price_per_acre
                     << ", урожай " << round.wheat.harvest << " бушелей"
                     << ", урожайность " << round.wheat.yield_per_acre
                     << ", крысы съели " << round.wheat.eaten_by_rats
                     << ", пшеницы осталось " << round.wheat.amount;

            io.WriteLine(line.str());
        }
    }

}
