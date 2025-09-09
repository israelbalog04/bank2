#include "BankSimulation.h"

namespace BankSim {

// Static member definitions
std::random_device SimulationUtility::rd;
std::mt19937 SimulationUtility::gen(SimulationUtility::rd());

}