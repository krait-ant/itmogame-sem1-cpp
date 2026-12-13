#ifndef HAMMURABI_SRC_GAME_MODULES_H_
#define HAMMURABI_SRC_GAME_MODULES_H_

#include <random>
#include <string>

#include "game_types.h"
#include "save_data.h"

namespace hammurabi {

class IFlavorProvider {
 public:
  virtual ~IFlavorProvider() = default;
  virtual void AppendFlavor(FlavorData* data) const = 0;
};

class PopulationModule : public ISaveable, public IFlavorProvider {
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

 private:
  void BeginYear();

  int population_;
  int deaths_last_year_;
  int arrivals_last_year_;
  bool plague_occurred_;
  bool game_over_;
  std::string game_over_reason_;
  std::mt19937 random_engine_;

  friend class Game;
};

class LandModule : public ISaveable, public IFlavorProvider {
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

 private:
  int acres_;
  int price_per_acre_;
  std::mt19937 random_engine_;
};

class WheatModule : public ISaveable, public IFlavorProvider {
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

 private:
  double amount_;
  double harvest_;
  int yield_per_acre_;
  int eaten_by_rats_;
  std::mt19937 random_engine_;
};

class RoundModule : public ISaveable, public IFlavorProvider {
 public:
  RoundModule();

  RoundStatus GetStatus() const;
  void MarkRoundStarted();
  void CompleteRound();
  bool IsGameOver() const;

  void Save(SaveData* data) const override;
  void Load(const SaveData& data) override;
  void AppendFlavor(FlavorData* data) const override;

 private:
  int round_number_;
  bool round_started_;
};

}  // namespace hammurabi

#endif  // HAMMURABI_SRC_GAME_MODULES_H_
