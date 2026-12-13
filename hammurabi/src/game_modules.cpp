#include "game_modules.h"

#include <algorithm>
#include <random>

namespace hammurabi {
namespace {

std::mt19937 CreateRandomEngine() {
  std::random_device device;
  return std::mt19937(device());
}

}  // namespace

PopulationModule::PopulationModule()
    : population_(kInitialPopulation),
      deaths_last_year_(0),
      arrivals_last_year_(0),
      plague_occurred_(false),
      game_over_(false),
      random_engine_(CreateRandomEngine()) {}

PopulationStatus PopulationModule::GetStatus() const {
  PopulationStatus status;
  status.population = population_;
  status.deaths_last_year = deaths_last_year_;
  status.arrivals_last_year = arrivals_last_year_;
  status.plague_occurred = plague_occurred_;
  status.game_over = game_over_;
  status.game_over_reason = game_over_reason_;
  return status;
}

void PopulationModule::BeginYear() {
  deaths_last_year_ = 0;
  arrivals_last_year_ = 0;
  plague_occurred_ = false;
}

int PopulationModule::ApplyFood(const int food) {
  const int population_before = population_;
  const int fed_people = std::min(population_, food / kFoodPerPerson);
  deaths_last_year_ = population_ - fed_people;
  population_ = fed_people;

  if (population_before > 0 && deaths_last_year_ * 100 > population_before * 45) {
    game_over_ = true;
    game_over_reason_ = "За один год от голода умерло более 45 процентов населения.";
  } else if (population_ == 0) {
    game_over_ = true;
    game_over_reason_ = "Все жители города умерли от голода.";
  }

  return deaths_last_year_;
}

void PopulationModule::AddArrivals(const int yield_per_acre, const double wheat_amount) {
  if (game_over_) {
    return;
  }

  double arrivals = deaths_last_year_ / 2.0 + (5 - yield_per_acre) * wheat_amount / 600.0 + 1.0;
  arrivals = std::max(0.0, std::min(50.0, arrivals));
  arrivals_last_year_ = static_cast<int>(arrivals);
  population_ += arrivals_last_year_;
}

void PopulationModule::ApplyPlague() {
  if (game_over_) {
    return;
  }

  std::uniform_int_distribution distribution(1, 100);
  plague_occurred_ = distribution(random_engine_) <= 15;
  if (plague_occurred_) {
    population_ /= 2;
    if (population_ == 0) {
      game_over_ = true;
      game_over_reason_ = "После чумы в городе не осталось жителей.";
    }
  }
}

bool PopulationModule::IsGameOver() const { return game_over_; }

void PopulationModule::Save(SaveData* data) const {
  const std::string section = "population";
  data->SetInt(section, "population", population_);
  data->SetInt(section, "deaths_last_year", deaths_last_year_);
  data->SetInt(section, "arrivals_last_year", arrivals_last_year_);
  data->SetBool(section, "plague_occurred", plague_occurred_);
  data->SetBool(section, "game_over", game_over_);
  data->SetString(section, "game_over_reason", game_over_reason_);
}

void PopulationModule::Load(const SaveData& data) {
  const std::string section = "population";
  data.GetInt(section, "population", &population_);
  data.GetInt(section, "deaths_last_year", &deaths_last_year_);
  data.GetInt(section, "arrivals_last_year", &arrivals_last_year_);
  data.GetBool(section, "plague_occurred", &plague_occurred_);
  data.GetBool(section, "game_over", &game_over_);
  data.GetString(section, "game_over_reason", &game_over_reason_);
}

void PopulationModule::AppendFlavor(FlavorData* data) const {
  data->items.push_back({"deaths", std::to_string(deaths_last_year_)});
  data->items.push_back({"arrivals", std::to_string(arrivals_last_year_)});
  data->items.push_back({"plague", plague_occurred_ ? "1" : "0"});
  data->items.push_back({"population", std::to_string(population_)});
}

LandModule::LandModule()
    : acres_(kInitialLandAcres), price_per_acre_(17),
      random_engine_(CreateRandomEngine()) {}

LandStatus LandModule::GetStatus() const {
  LandStatus status;
  status.acres = acres_;
  status.price_per_acre = price_per_acre_;
  return status;
}

void LandModule::GeneratePrice() {
  std::uniform_int_distribution distribution(17, 26);
  price_per_acre_ = distribution(random_engine_);
}

int LandModule::GetMaxBuyAcres(const double wheat_amount) const {
  if (price_per_acre_ <= 0) {
    return 0;
  }

  return std::max(0, static_cast<int>(wheat_amount / price_per_acre_));
}

int LandModule::GetMaxSellAcres(const int buy_acres) const {
  return acres_ + buy_acres;
}

double LandModule::ApplyTrade(const int buy_acres, const int sell_acres) {
  acres_ += buy_acres - sell_acres;

  return static_cast<double>(sell_acres - buy_acres) * price_per_acre_;
}

void LandModule::Save(SaveData* data) const {
  const std::string section = "land";
  data->SetInt(section, "acres", acres_);
  data->SetInt(section, "price_per_acre", price_per_acre_);
}

void LandModule::Load(const SaveData& data) {
  const std::string section = "land";
  data.GetInt(section, "acres", &acres_);
  data.GetInt(section, "price_per_acre", &price_per_acre_);
}

void LandModule::AppendFlavor(FlavorData* data) const {
  data->items.push_back({"acres", std::to_string(acres_)});
  data->items.push_back({"price", std::to_string(price_per_acre_)});
}

WheatModule::WheatModule()
    : amount_(kInitialWheat),
      harvest_(0.0),
      yield_per_acre_(0),
      eaten_by_rats_(0),
      random_engine_(CreateRandomEngine()) {}

WheatStatus WheatModule::GetStatus() const {
  WheatStatus status;
  status.amount = amount_;
  status.harvest = harvest_;
  status.yield_per_acre = yield_per_acre_;
  status.eaten_by_rats = eaten_by_rats_;
  return status;
}

double WheatModule::GetAmount() const { return amount_; }

void WheatModule::BeginYear() {
  harvest_ = 0.0;
  yield_per_acre_ = 0;
  eaten_by_rats_ = 0;
}

void WheatModule::ApplyTrade(const double wheat_change) {
  amount_ += wheat_change;
}

void WheatModule::ConsumeFood(const int food) {
  amount_ -= food;
  if (amount_ < 0.0) {
    amount_ = 0.0;
  }
}

void WheatModule::UseSeeds(const int acres_to_seed) {
  amount_ -= acres_to_seed * kSeedWheatPerAcre;
  if (amount_ < 0.0) {
    amount_ = 0.0;
  }
}

void WheatModule::Harvest(const int acres_seeded) {
  std::uniform_int_distribution distribution(1, 6);
  yield_per_acre_ = distribution(random_engine_);
  harvest_ = static_cast<double>(acres_seeded * yield_per_acre_);
  amount_ += harvest_;
}

void WheatModule::ApplyRats() {
  const int max_rats = std::max(0, static_cast<int>(amount_ * 0.07));
  std::uniform_int_distribution distribution(0, max_rats);
  eaten_by_rats_ = distribution(random_engine_);
  amount_ -= eaten_by_rats_;
}

void WheatModule::Save(SaveData* data) const {
  const std::string section = "wheat";
  data->SetDouble(section, "amount", amount_);
  data->SetDouble(section, "harvest", harvest_);
  data->SetInt(section, "yield_per_acre", yield_per_acre_);
  data->SetInt(section, "eaten_by_rats", eaten_by_rats_);
}

void WheatModule::Load(const SaveData& data) {
  const std::string section = "wheat";
  data.GetDouble(section, "amount", &amount_);
  data.GetDouble(section, "harvest", &harvest_);
  data.GetInt(section, "yield_per_acre", &yield_per_acre_);
  data.GetInt(section, "eaten_by_rats", &eaten_by_rats_);
}

void WheatModule::AppendFlavor(FlavorData* data) const {
  data->items.push_back({"harvest", std::to_string(static_cast<int>(harvest_))});
  data->items.push_back({"yield", std::to_string(yield_per_acre_)});
  data->items.push_back({"rats", std::to_string(eaten_by_rats_)});
  data->items.push_back({"wheat", std::to_string(amount_)});
}

RoundModule::RoundModule() : round_number_(1), round_started_(false) {}

RoundStatus RoundModule::GetStatus() const {
  RoundStatus status;
  status.round_number = round_number_;
  status.round_started = round_started_;
  return status;
}

void RoundModule::MarkRoundStarted() { round_started_ = true; }

void RoundModule::CompleteRound() {
  ++round_number_;
  round_started_ = false;
}

bool RoundModule::IsGameOver() const { return round_number_ > kMaxRounds; }

void RoundModule::Save(SaveData* data) const {
  const std::string section = "round";
  data->SetInt(section, "round_number", round_number_);
  data->SetBool(section, "round_started", round_started_);
}

void RoundModule::Load(const SaveData& data) {
  const std::string section = "round";
  data.GetInt(section, "round_number", &round_number_);
  data.GetBool(section, "round_started", &round_started_);
}

void RoundModule::AppendFlavor(FlavorData* data) const {
  data->items.push_back({"round", std::to_string(round_number_)});
}

}  // namespace hammurabi
