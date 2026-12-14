#pragma once
#include <string>
#include "types.h"

PlaneInfo getPlaneInfo(int planeType);

std::string createEmptySeats(int planeType);

void drawCabin(int planeType, const std::string& seatsState);

int seatCodeToIndex(int planeType, const std::string& seatCode);
