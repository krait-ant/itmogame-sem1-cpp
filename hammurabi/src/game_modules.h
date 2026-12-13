#ifndef HAMMURABI_SRC_GAME_MODULES_H_
#define HAMMURABI_SRC_GAME_MODULES_H_

#include <random>
#include <string>

#include "game_types.h"
#include "save_data.h"

namespace hammurabi {

    class IFlavorProvider
    {
        public:
            virtual ~IFlavorProvider() = default;
            virtual void AppendFlavor(FlavorData* data) const = 0;
    };

    class PopulationModule : public ISaveable, public IFlavorProvider {
        void BeginYear();

        int _population;
        int _deaths_last_year;
        int _arrivals_last_year;
        bool _plague_occurred;
        bool _game_over;
        std::string _game_over_reason;
        std::mt19937 _random_engine;

        friend class Game;

        public:
            PopulationModule();

            PopulationStatus GetStatus() const;
            int ApplyFood(int food);
            void AddArrivals(int yield_per_acre, double wheat_amount);
            void ApplyPlague();
            bool IsGameOver() const;

            void Save(SaveData* data) const override;
            void Load(const SaveData& data) override;
            void AppendFlavor(FlavorData* data) const override;
    };

    class LandModule : public ISaveable, public IFlavorProvider
    {
        int _acres;
        int _price_per_acre;
        std::mt19937 _random_engine;

        public:
            LandModule();

            LandStatus GetStatus() const;
            void GeneratePrice();
            int GetMaxBuyAcres(double wheat_amount) const;
            int GetMaxSellAcres(int buy_acres) const;
            double ApplyTrade(int buy_acres, int sell_acres);

            void Save(SaveData* data) const override;
            void Load(const SaveData& data) override;
            void AppendFlavor(FlavorData* data) const override;
    };

    class WheatModule : public ISaveable, public IFlavorProvider
    {
        double _amount;
        double _harvest;
        int _yield_per_acre;
        int _eaten_by_rats;
        std::mt19937 _random_engine;

        public:
            WheatModule();

            WheatStatus GetStatus() const;
            double GetAmount() const;
            void ApplyTrade(double wheat_change);
            void BeginYear();
            void ConsumeFood(int food);
            void UseSeeds(int acres_to_seed);
            void Harvest(int acres_seeded);
            void ApplyRats();

            void Save(SaveData* data) const override;
            void Load(const SaveData& data) override;
            void AppendFlavor(FlavorData* data) const override;
    };

    class RoundModule : public ISaveable, public IFlavorProvider
    {
        int _round_number;
        bool _round_started;

        public:
            RoundModule();

            RoundStatus GetStatus() const;
            void MarkRoundStarted();
            void CompleteRound();
            bool IsGameOver() const;

            void Save(SaveData* data) const override;
            void Load(const SaveData& data) override;
            void AppendFlavor(FlavorData* data) const override;
    };

}

#endif
