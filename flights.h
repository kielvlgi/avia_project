#pragma once
#include <string>
#include <vector>
#include "types.h"


std::vector<Flight> loadFlights(const std::string& filename);

std::vector<std::string> getCities(const std::vector<Flight>& flights);

std::vector<Flight> findFlightsByCity(const std::vector<Flight>& flights, const std::string& city);

void printFlights(const std::vector<Flight>& flights);
