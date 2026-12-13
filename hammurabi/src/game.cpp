#include "game.h"

#include <algorithm>
#include <sstream>

#include "end_game.h"
#include "flavor.h"
#include "game_types.h"

namespace hammurabi
{

    Game::Game(
        ConsoleIo* io,
        PopulationModule* population,
        LandModule* land,
        WheatModule* wheat,
        RoundModule* round,
        GameHistory* history,
        const std::vector<ISaveable*>& saveable_modules)
        : io_(io),
        population_(population),
        land_(land),
        wheat_(wheat),
        round_(round),
        history_(history),
        saveable_modules_(saveable_modules)
    {
        flavor_modules_.push_back(round_);
        flavor_modules_.push_back(population_);
        flavor_modules_.push_back(wheat_);
        flavor_modules_.push_back(land_);
    }

    bool Game::IsGameOver() const
    {
        return population_->IsGameOver() || round_->IsGameOver();
    }

    bool Game::SaveProgress() const
    {
        std::string error;

        if (!SaveGame(saveable_modules_, &error))
        {
            io_->WriteLine("Не удалось сохранить игру: " + error);

            return false;
        }

        return true;
    }

    void Game::ShowRoundReport() const
    {
        const FlavorData flavor = CollectFlavor(flavor_modules_);
        constexpr TextFlavorAdapter adapter;
        const std::vector<std::string> lines = adapter.ToLines(flavor);

        for (const std::string& line : lines)
        {
            io_->WriteLine(line);
        }

        io_->WriteLine("");
    }

    bool Game::ReadDecisions(int* buy_acres, int* sell_acres, int* food, int* acres_to_seed) const
    {
        const int max_buy = land_->GetMaxBuyAcres(wheat_->GetAmount());

        if (!io_->ReadInt("Сколько акров земли повелеваешь купить? ", 0, max_buy, buy_acres))
        {
            return false;
        }

        const int max_sell = land_->GetMaxSellAcres(*buy_acres);

        if (!io_->ReadInt("Сколько акров земли повелеваешь продать? ", 0, max_sell, sell_acres))
        {
            return false;
        }

        const LandStatus land_status = land_->GetStatus();
        const double wheat_after_trade =
            wheat_->GetAmount()
            + static_cast<double>(*sell_acres - *buy_acres) * land_status.price_per_acre;
        const int max_food = std::max(0, static_cast<int>(wheat_after_trade));

        if (!io_->ReadInt("Сколько бушелей пшеницы повелеваешь съесть? ", 0, max_food, food))
        {
            return false;
        }

        const int acres_after_trade = land_status.acres + *buy_acres - *sell_acres;
        const int max_by_population = population_->GetStatus().population * kMaxAcresPerPerson;
        const double wheat_after_food = wheat_after_trade - *food;
        const int max_by_seeds = std::max(0, static_cast<int>(wheat_after_food / kSeedWheatPerAcre));
        const int max_seed = std::min(acres_after_trade, std::min(max_by_population, max_by_seeds));

        return io_->ReadInt(
            "Сколько акров земли повелеваешь засеять? ",
            0,
            std::max(
                0,
                max_seed),
                acres_to_seed);
    }

    void Game::PlayRound(const int buy_acres, const int sell_acres, const int food, const int acres_to_seed) const
    {
        const int round_number = round_->GetStatus().round_number;
        const int population_before = population_->GetStatus().population;

        population_->BeginYear();
        wheat_->BeginYear();
        const double wheat_change = land_->ApplyTrade(buy_acres, sell_acres);
        wheat_->ApplyTrade(wheat_change);
        wheat_->ConsumeFood(food);
        wheat_->UseSeeds(acres_to_seed);

        population_->ApplyFood(food);

        if (!population_->IsGameOver())
        {
            wheat_->Harvest(acres_to_seed);
            wheat_->ApplyRats();
            const WheatStatus wheat_status = wheat_->GetStatus();
            population_->AddArrivals(wheat_status.yield_per_acre, wheat_status.amount);
            population_->ApplyPlague();
        }

        RoundSnapshot snapshot;
        snapshot.round_number = round_number;
        snapshot.population_before = population_before;
        snapshot.population = population_->GetStatus();
        snapshot.land = land_->GetStatus();
        snapshot.wheat = wheat_->GetStatus();
        history_->AddRound(snapshot);

        round_->CompleteRound();
    }

    void Game::Run() const
    {
        while (!IsGameOver())
        {
            if (!round_->GetStatus().round_started)
            {
                land_->GeneratePrice();
                round_->MarkRoundStarted();
            }

            ShowRoundReport();

            bool continue_round = true;

            if (!io_->ReadBool("Начать этот раунд? (y/n) ", &continue_round))
            {
                SaveProgress();

                return;
            }

            if (!continue_round)
            {
                SaveProgress();
                io_->WriteLine("Игра сохранена. До встречи, повелитель!");

                return;
            }

            int buy_acres = 0;
            int sell_acres = 0;
            int food = 0;
            int acres_to_seed = 0;

            if (!ReadDecisions(&buy_acres, &sell_acres, &food, &acres_to_seed))
            {
                SaveProgress();
                io_->WriteLine("Ввод завершён. Игра сохранена.");

                return;
            }

            PlayRound(buy_acres, sell_acres, food, acres_to_seed);
            SaveProgress();
        }

        const bool completed_ten_rounds = round_->IsGameOver() && !population_->IsGameOver();
        ShowEndGame(*io_, *history_, population_->GetStatus(), land_->GetStatus(), completed_ten_rounds);
    }

}    // namespace hammurabi
