#pragma once

#include "Protocol.hpp"
#include "Types.hpp"

struct Message
{
    MessageType type;
    UnitId sender;
};