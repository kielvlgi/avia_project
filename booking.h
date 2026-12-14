#pragma once
#include <string>
#include <vector>

std::string loadSeats(int flightId, int planeType, const std::string& filename);

void saveSeats(int flightId, const std::string& seatsState, const std::string& filename);

std::vector<std::string> selectAndBookSeats(int planeType, std::string& seatsState);
