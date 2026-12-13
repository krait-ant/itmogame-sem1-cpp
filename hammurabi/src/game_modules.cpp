#include "game_modules.h"

#include <algorithm>
#include <random>

namespace hammurabi
{
    namespace
    {
        std::mt19937 CreateRandomEngine()
        {
            std::random_device device;
            return std::mt19937(device());
        }
    }

    PopulationModule::PopulationModule()
        : _population(kInitialPopulation),
        _deaths_last_year(0),
        _arrivals_last_year(0),
        _plague_occurred(false),
        _game_over(false),
        _random_engine(CreateRandomEngine())
    {
    }

    PopulationStatus PopulationModule::GetStatus() const
    {
        PopulationStatus status;
        status.population = _population;
        status.deaths_last_year = _deaths_last_year;
        status.arrivals_last_year = _arrivals_last_year;
        status.plague_occurred = _plague_occurred;
        status.game_over = _game_over;
        status.game_over_reason = _game_over_reason;
        return status;
    }

    void PopulationModule::BeginYear()
    {
        _deaths_last_year = 0;
        _arrivals_last_year = 0;
        _plague_occurred = false;
    }

    int PopulationModule::ApplyFood(const int food)
    {
        const int population_before = _population;
        const int fed_people = std::min(_population, food / kFoodPerPerson);
        _deaths_last_year = _population - fed_people;
        _population = fed_people;

        if (population_before > 0 && _deaths_last_year * 100 > population_before * 45)
        {
            _game_over = true;
            _game_over_reason = "За один год от голода умерло более 45 процентов населения.";
        }
        else if (_population == 0)
        {
            _game_over = true;
            _game_over_reason = "Все жители города умерли от голода.";
        }

        return _deaths_last_year;
    }

    void PopulationModule::AddArrivals(const int yield_per_acre, const double wheat_amount)
    {
        if (_game_over)
        {
            return;
        }

        double arrivals = _deaths_last_year / 2.0 + (5 - yield_per_acre) * wheat_amount / 600.0 + 1.0;
        arrivals = std::max(0.0, std::min(50.0, arrivals));
        _arrivals_last_year = static_cast<int>(arrivals);
        _population += _arrivals_last_year;
    }

    void PopulationModule::ApplyPlague()
    {
        if (_game_over)
        {
            return;
        }

        std::uniform_int_distribution distribution(1, 100);
        _plague_occurred = distribution(_random_engine) <= 15;

        if (!_plague_occurred)
        {
            return;
        }

        _population /= 2;

        if (_population == 0)
        {
            _game_over = true;
            _game_over_reason = "После чумы в городе не осталось жителей.";
        }
    }

    bool PopulationModule::IsGameOver() const
    {
        return _game_over;
    }

    void PopulationModule::Save(SaveData* data) const
    {
        const std::string section = "population";
        data->SetInt(section, "population", _population);
        data->SetInt(section, "deaths_last_year", _deaths_last_year);
        data->SetInt(section, "arrivals_last_year", _arrivals_last_year);
        data->SetBool(section, "plague_occurred", _plague_occurred);
        data->SetBool(section, "game_over", _game_over);
        data->SetString(section, "game_over_reason", _game_over_reason);
    }

    void PopulationModule::Load(const SaveData& data)
    {
        const std::string section = "population";
        data.GetInt(section, "population", &_population);
        data.GetInt(section, "deaths_last_year", &_deaths_last_year);
        data.GetInt(section, "arrivals_last_year", &_arrivals_last_year);
        data.GetBool(section, "plague_occurred", &_plague_occurred);
        data.GetBool(section, "game_over", &_game_over);
        data.GetString(section, "game_over_reason", &_game_over_reason);
    }

    void PopulationModule::AppendFlavor(FlavorData* data) const
    {
        data->items.push_back({"deaths", std::to_string(_deaths_last_year)});
        data->items.push_back({"arrivals", std::to_string(_arrivals_last_year)});
        data->items.push_back({"plague", _plague_occurred ? "1" : "0"});
        data->items.push_back({"population", std::to_string(_population)});
    }

    LandModule::LandModule() : _acres(kInitialLandAcres), _price_per_acre(17), _random_engine(CreateRandomEngine())
    {
    }

    LandStatus LandModule::GetStatus() const
    {
        LandStatus status;
        status.acres = _acres;
        status.price_per_acre = _price_per_acre;
        return status;
    }

    void LandModule::GeneratePrice()
    {
        std::uniform_int_distribution distribution(17, 26);
        _price_per_acre = distribution(_random_engine);
    }

    int LandModule::GetMaxBuyAcres(const double wheat_amount) const
    {
        if (_price_per_acre <= 0)
        {
            return 0;
        }

        return std::max(0, static_cast<int>(wheat_amount / _price_per_acre));
    }

    int LandModule::GetMaxSellAcres(const int buy_acres) const
    {
        return _acres + buy_acres;
    }

    double LandModule::ApplyTrade(const int buy_acres, const int sell_acres)
    {
        _acres += buy_acres - sell_acres;

        return static_cast<double>(sell_acres - buy_acres) * _price_per_acre;
    }

    void LandModule::Save(SaveData* data) const
    {
        const std::string section = "land";
        data->SetInt(section, "acres", _acres);
        data->SetInt(section, "price_per_acre", _price_per_acre);
    }

    void LandModule::Load(const SaveData& data)
    {
        const std::string section = "land";
        data.GetInt(section, "acres", &_acres);
        data.GetInt(section, "price_per_acre", &_price_per_acre);
    }

    void LandModule::AppendFlavor(FlavorData* data) const
    {
        data->items.push_back({"acres", std::to_string(_acres)});
        data->items.push_back({"price", std::to_string(_price_per_acre)});
    }

    WheatModule::WheatModule()
        : _amount(kInitialWheat),
        _harvest(0.0),
        _yield_per_acre(0),
        _eaten_by_rats(0),
        _random_engine(CreateRandomEngine())
    {
    }

    WheatStatus WheatModule::GetStatus() const
    {
        WheatStatus status;
        status.amount = _amount;
        status.harvest = _harvest;
        status.yield_per_acre = _yield_per_acre;
        status.eaten_by_rats = _eaten_by_rats;
        return status;
    }

    double WheatModule::GetAmount() const
    {
        return _amount;
    }

    void WheatModule::BeginYear()
    {
        _harvest = 0.0;
        _yield_per_acre = 0;
        _eaten_by_rats = 0;
    }

    void WheatModule::ApplyTrade(const double wheat_change)
    {
        _amount += wheat_change;
    }

    void WheatModule::ConsumeFood(const int food)
    {
        _amount -= food;

        if (_amount < 0.0)
        {
            _amount = 0.0;
        }
    }

    void WheatModule::UseSeeds(const int acres_to_seed)
    {
        _amount -= acres_to_seed * kSeedWheatPerAcre;

        if (_amount < 0.0)
        {
            _amount = 0.0;
        }
    }

    void WheatModule::Harvest(const int acres_seeded)
    {
        std::uniform_int_distribution distribution(1, 6);
        _yield_per_acre = distribution(_random_engine);
        _harvest = static_cast<double>(acres_seeded * _yield_per_acre);
        _amount += _harvest;
    }

    void WheatModule::ApplyRats()
    {
        const int max_rats = std::max(0, static_cast<int>(_amount * 0.07));
        std::uniform_int_distribution distribution(0, max_rats);
        _eaten_by_rats = distribution(_random_engine);
        _amount -= _eaten_by_rats;
    }

    void WheatModule::Save(SaveData* data) const
    {
        const std::string section = "wheat";
        data->SetDouble(section, "amount", _amount);
        data->SetDouble(section, "harvest", _harvest);
        data->SetInt(section, "yield_per_acre", _yield_per_acre);
        data->SetInt(section, "eaten_by_rats", _eaten_by_rats);
    }

    void WheatModule::Load(const SaveData& data)
    {
        const std::string section = "wheat";
        data.GetDouble(section, "amount", &_amount);
        data.GetDouble(section, "harvest", &_harvest);
        data.GetInt(section, "yield_per_acre", &_yield_per_acre);
        data.GetInt(section, "eaten_by_rats", &_eaten_by_rats);
    }

    void WheatModule::AppendFlavor(FlavorData* data) const
    {
        data->items.push_back({"harvest", std::to_string(static_cast<int>(_harvest))});
        data->items.push_back({"yield", std::to_string(_yield_per_acre)});
        data->items.push_back({"rats", std::to_string(_eaten_by_rats)});
        data->items.push_back({"wheat", std::to_string(_amount)});
    }

    RoundModule::RoundModule() : _round_number(1), _round_started(false)
    {
    }

    RoundStatus RoundModule::GetStatus() const
    {
        RoundStatus status;
        status.round_number = _round_number;
        status.round_started = _round_started;
        return status;
    }

    void RoundModule::MarkRoundStarted()
    {
        _round_started = true;
    }

    void RoundModule::CompleteRound()
    {
        ++_round_number;
        _round_started = false;
    }

    bool RoundModule::IsGameOver() const
    {
        return _round_number > kMaxRounds;
    }

    void RoundModule::Save(SaveData* data) const
    {
        const std::string section = "round";
        data->SetInt(section, "round_number", _round_number);
        data->SetBool(section, "round_started", _round_started);
    }

    void RoundModule::Load(const SaveData& data)
    {
        const std::string section = "round";
        data.GetInt(section, "round_number", &_round_number);
        data.GetBool(section, "round_started", &_round_started);
    }

    void RoundModule::AppendFlavor(FlavorData* data) const
    {
        data->items.push_back({"round", std::to_string(_round_number)});
    }

}
