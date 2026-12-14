#pragma once
#include <iostream>
#include <string>
#include <vector>

struct Flight {
    int id = 0;
    std::string city;
    std::string day;
    std::string time;
    int planeType = 1;
    int price = 0;
};

struct PlaneInfo {
    int type = 1;
    std::string name;
    int rows = 0;
    int leftSeats = 0;
    int rightSeats = 0;
};

struct Ticket {
    int orderId = 0;
    std::string surname;
    std::string phone;
    int flightId = 0;
    std::string city;
    std::string day;
    std::string time;
    std::string seats;
    int totalPrice = 0;
};

inline std::string readLineConsole() {
    std::string line;
    std::getline(std::cin, line);
    return line;
}
