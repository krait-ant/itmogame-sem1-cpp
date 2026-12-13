#include "game_history.h"

#include <string>

namespace hammurabi
{
    namespace
    {

        std::string MakeKey(const int round_number, const std::string& field)
        {
            return "r" + std::to_string(round_number) + "_" + field;
        }

        void SaveSnapshot(const RoundSnapshot& snapshot, SaveData* data)
        {
            const std::string section = "history";
            const int round_number = snapshot.round_number;

            data->SetInt(section, MakeKey(round_number, "round_number"), snapshot.round_number);
            data->SetInt(section, MakeKey(round_number, "population_before"), snapshot.population_before);
            data->SetInt(section, MakeKey(round_number, "population"), snapshot.population.population);
            data->SetInt(section, MakeKey(round_number, "deaths"), snapshot.population.deaths_last_year);
            data->SetInt(section, MakeKey(round_number, "arrivals"), snapshot.population.arrivals_last_year);
            data->SetBool(section, MakeKey(round_number, "plague"), snapshot.population.plague_occurred);
            data->SetBool(section, MakeKey(round_number, "game_over"), snapshot.population.game_over);
            data->SetString(section, MakeKey(round_number, "game_over_reason"), snapshot.population.game_over_reason);
            data->SetInt(section, MakeKey(round_number, "acres"), snapshot.land.acres);
            data->SetInt(section, MakeKey(round_number, "price"), snapshot.land.price_per_acre);
            data->SetDouble(section, MakeKey(round_number, "wheat"), snapshot.wheat.amount);
            data->SetDouble(section, MakeKey(round_number, "harvest"), snapshot.wheat.harvest);
            data->SetInt(section, MakeKey(round_number, "yield"), snapshot.wheat.yield_per_acre);
            data->SetInt(section, MakeKey(round_number, "rats"), snapshot.wheat.eaten_by_rats);
        }

        void LoadSnapshot(const int round_number, const SaveData& data, RoundSnapshot* snapshot)
        {
            const std::string section = "history";
            snapshot->round_number = round_number;

            data.GetInt(section, MakeKey(round_number, "round_number"), &snapshot->round_number);
            data.GetInt(section, MakeKey(round_number, "population_before"), &snapshot->population_before);
            data.GetInt(section, MakeKey(round_number, "population"), &snapshot->population.population);
            data.GetInt(section, MakeKey(round_number, "deaths"), &snapshot->population.deaths_last_year);
            data.GetInt(section, MakeKey(round_number, "arrivals"), &snapshot->population.arrivals_last_year);
            data.GetBool(section, MakeKey(round_number, "plague"), &snapshot->population.plague_occurred);
            data.GetBool(section, MakeKey(round_number, "game_over"), &snapshot->population.game_over);
            data.GetString(section, MakeKey(round_number, "game_over_reason"), &snapshot->population.game_over_reason);
            data.GetInt(section, MakeKey(round_number, "acres"), &snapshot->land.acres);
            data.GetInt(section, MakeKey(round_number, "price"), &snapshot->land.price_per_acre);
            data.GetDouble(section, MakeKey(round_number, "wheat"), &snapshot->wheat.amount);
            data.GetDouble(section, MakeKey(round_number, "harvest"), &snapshot->wheat.harvest);
            data.GetInt(section, MakeKey(round_number, "yield"), &snapshot->wheat.yield_per_acre);
            data.GetInt(section, MakeKey(round_number, "rats"), &snapshot->wheat.eaten_by_rats);
        }

    }

    void GameHistory::AddRound(const RoundSnapshot& snapshot)
    {
        rounds_.push_back(snapshot);
    }

    const std::vector<RoundSnapshot>& GameHistory::GetRounds() const
    {
        return rounds_;
    }

    void GameHistory::Save(SaveData* data) const
    {
        const std::string section = "history";
        data->SetInt(section, "count", static_cast<int>(rounds_.size()));

        for (const RoundSnapshot& snapshot : rounds_)
        {
            SaveSnapshot(snapshot, data);
        }
    }

    void GameHistory::Load(const SaveData& data)
    {
        rounds_.clear();
        int count = 0;

        if (!data.GetInt("history", "count", &count) || count < 0)
        {
            return;
        }

        if (count > kMaxRounds)
        {
            count = kMaxRounds;
        }

        for (int i = 1; i <= count; ++i)
        {
            RoundSnapshot snapshot;
            LoadSnapshot(i, data, &snapshot);
            rounds_.push_back(snapshot);
        }
    }

}
