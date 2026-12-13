#ifndef HAMMURABI_SRC_END_GAME_H_
#define HAMMURABI_SRC_END_GAME_H_

#include <string>
#include <vector>

#include "console_io.h"
#include "game_history.h"
#include "game_types.h"

namespace hammurabi {

double CalculateAverageDeathPercent(
    const std::vector<RoundSnapshot>& rounds);
double CalculateLandPerPerson(int acres, int population);
std::string GetFinalGrade(double average_death_percent,
                          double land_per_person);

void ShowEndGame(const ConsoleIo& io, const GameHistory& history,
                 const PopulationStatus& population, const LandStatus& land,
                 bool completed_ten_rounds);

}  // namespace hammurabi

#endif  // HAMMURABI_SRC_END_GAME_H_
