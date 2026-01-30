#pragma once

#include <string>
#include <chrono>
#include "UnitState.h"

struct UnitInfo
{
    std::string unitId;
    UnitState state = UnitState::OFFLINE;
    std::chrono::steady_clock::time_point lastHeartbeat;
};
