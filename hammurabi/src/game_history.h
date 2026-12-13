#ifndef HAMMURABI_SRC_GAME_HISTORY_H_
#define HAMMURABI_SRC_GAME_HISTORY_H_

#include <vector>

#include "game_types.h"
#include "save_data.h"

namespace hammurabi
{
    class GameHistory : public ISaveable
    {
        std::vector<RoundSnapshot> rounds_;

        public:
            void AddRound(const RoundSnapshot& snapshot);
            const std::vector<RoundSnapshot>& GetRounds() const;

            void Save(SaveData* data) const override;
            void Load(const SaveData& data) override;
    };
}

#endif
