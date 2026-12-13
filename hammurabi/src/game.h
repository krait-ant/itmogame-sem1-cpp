#ifndef HAMMURABI_SRC_GAME_H_
#define HAMMURABI_SRC_GAME_H_

#include <vector>

#include "console_io.h"
#include "game_history.h"
#include "game_modules.h"
#include "save_data.h"

namespace hammurabi
{
    class Game
    {
        bool IsGameOver() const;
        bool SaveProgress() const;
        bool ReadDecisions(int* buy_acres, int* sell_acres, int* food, int* acres_to_seed) const;
        void ShowRoundReport() const;
        void PlayRound(int buy_acres, int sell_acres, int food, int acres_to_seed) const;

        ConsoleIo* io_;
        PopulationModule* population_;
        LandModule* land_;
        WheatModule* wheat_;
        RoundModule* round_;
        GameHistory* history_;
        std::vector<ISaveable*> saveable_modules_;
        std::vector<IFlavorProvider*> flavor_modules_;

        public:
            Game(
                    ConsoleIo* io,
                    PopulationModule* population,
                    LandModule* land,
                    WheatModule* wheat,
                    RoundModule* round,
                    GameHistory* history,
                    const std::vector<ISaveable*>& saveable_modules);

            void Run() const;
    };
}

#endif
