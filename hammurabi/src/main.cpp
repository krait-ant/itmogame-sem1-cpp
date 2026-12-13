#include <iostream>
#include <vector>

#include "console_io.h"
#include "game.h"
#include "game_history.h"
#include "game_modules.h"
#include "save_data.h"

int main()
{
    using namespace hammurabi;

    ConsoleIo io;
    PopulationModule population;
    LandModule land;
    WheatModule wheat;
    RoundModule round;
    GameHistory history;

    std::vector<ISaveable*> saveable_modules =
    {
        &population,
        &land,
        &wheat,
        &round,
        &history
    };

    if (SaveFileExists())
    {
        bool continue_saved_game = false;

        if (!io.ReadBool("Найдено сохранение. Продолжить предыдущую игру? (y/n) ", &continue_saved_game))
        {
            return 0;
        }

        if (continue_saved_game)
        {
            std::string error;

            if (!LoadGame(saveable_modules, &error))
            {
                io.WriteLine("Не удалось загрузить сохранение: " + error);
                io.WriteLine("Будет начата новая игра.");
            }
            else
            {
                io.WriteLine("Сохранённая игра загружена.");
            }
        }
        else
        {
            io.WriteLine("Начинаем новую игру.");
        }
    }

    Game game(&io, &population, &land, &wheat, &round, &history, saveable_modules);
    game.Run();

    return 0;
}
