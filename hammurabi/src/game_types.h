#ifndef HAMMURABI_SRC_GAME_TYPES_H_
#define HAMMURABI_SRC_GAME_TYPES_H_

#include <string>
#include <vector>

namespace hammurabi
{
    constexpr int kMaxRounds = 10;
    constexpr int kInitialPopulation = 100;
    constexpr int kInitialLandAcres = 1000;
    constexpr double kInitialWheat = 2800.0;
    constexpr int kFoodPerPerson = 20;
    constexpr int kMaxAcresPerPerson = 10;
    constexpr double kSeedWheatPerAcre = 0.5;
    constexpr char kSaveFileName[] = "hammurabi.save";
    constexpr char kGameVersion[] = "1.0";

    struct PopulationStatus
    {
        int population = 0;
        int deaths_last_year = 0;
        int arrivals_last_year = 0;
        bool plague_occurred = false;
        bool game_over = false;
        std::string game_over_reason;
    };

    struct LandStatus
    {
        int acres = 0;
        int price_per_acre = 0;
    };

    struct WheatStatus
    {
        double amount = 0.0;
        double harvest = 0.0;
        int yield_per_acre = 0;
        int eaten_by_rats = 0;
    };

    struct RoundStatus
    {
        int round_number = 1;
        bool round_started = false;
    };

    struct RoundSnapshot
    {
        int round_number = 0;
        int population_before = 0;
        PopulationStatus population;
        LandStatus land;
        WheatStatus wheat;
    };

    struct FlavorItem
    {
        std::string key;
        std::string value;
    };

    struct FlavorData
    {
        std::vector<FlavorItem> items;
    };

}

#endif
