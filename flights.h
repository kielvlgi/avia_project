#pragma once
#include <string>
#include <vector>
#include "types.h"

// ============================================================
// МОДУЛЬ: Направления и поиск рейсов
// ОТВЕТСТВЕННЫЙ: Котов
// ============================================================

// 1. Загрузить все рейсы из текстового файла (например, "flights.txt")
std::vector<Flight> loadFlights(const std::string& filename);

// 2. Получить список уникальных городов (без повторов)
std::vector<std::string> getCities(const std::vector<Flight>& flights);

// 3. Найти все рейсы, которые летят в указанный город
std::vector<Flight> findFlightsByCity(const std::vector<Flight>& flights, const std::string& city);

// 4. Красиво вывести список рейсов в консоль в виде таблицы
void printFlights(const std::vector<Flight>& flights);
