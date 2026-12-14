#include "flights.h"
#include "planes.h"
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

// ============================================================
// МОДУЛЬ: Направления и поиск рейсов
// ОТВЕТСТВЕННЫЙ: Котов
// ============================================================

vector<Flight> loadFlights(const string& filename) {
    vector<Flight> flights;
    ifstream file(filename);

    if (!file.is_open()) {
        ofstream out(filename);
        out << "101;Москва;Вторник;12:30;1;4500\n";
        out << "102;Москва;Суббота;16:25;2;5200\n";
        out << "103;Сочи;Среда;09:15;3;6100\n";
        out << "104;Сочи;Воскресенье;18:40;1;5800\n";
        out << "105;Казань;Понедельник;08:00;1;3500\n";
        out << "106;Казань;Пятница;14:00;2;3900\n";
        out << "107;Санкт-Петербург;Четверг;11:10;3;4800\n";
        out << "108;Санкт-Петербург;Суббота;20:15;2;5100\n";
        out.close();

        file.open(filename);
    }

    Flight f;
    string text;

    while (getline(file, text, ';')) {
        f.id = stoi(text);
        getline(file, f.city, ';');
        getline(file, f.day, ';');
        getline(file, f.time, ';');
        getline(file, text, ';');
        f.planeType = stoi(text);
        getline(file, text);
        f.price = stoi(text);

        flights.push_back(f);
    }

    file.close();
    return flights;
}

vector<string> getCities(const vector<Flight>& flights) {
    vector<string> cities;

    for (int i = 0; i < flights.size(); i++) {
        bool found = false;

        for (int j = 0; j < cities.size(); j++) {
            if (cities[j] == flights[i].city) {
                found = true;
            }
        }

        if (found == false) {
            cities.push_back(flights[i].city);
        }
    }

    return cities;
}

vector<Flight> findFlightsByCity(const vector<Flight>& flights, const string& city) {
    vector<Flight> result;

    for (int i = 0; i < flights.size(); i++) {
        if (flights[i].city == city) {
            result.push_back(flights[i]);
        }
    }

    return result;
}

void printFlights(const vector<Flight>& flights) {
    if (flights.size() == 0) {
        cout << "Рейсы не найдены." << endl;
        return;
    }

    cout << left;

    cout << setw(5) << "ID"
         << setw(17) << "Город"
         << setw(13) << "День"
         << setw(7) << "Время"
         << setw(16) << "Самолёт"
         << "Цена" << endl;

    for (int i = 0; i < flights.size(); i++) {
        string plane = getPlaneInfo(flights[i].planeType).name;

        cout << setw(5) << flights[i].id
             << setw(17) << flights[i].city
             << setw(13) << flights[i].day
             << setw(7) << flights[i].time
             << setw(16) << plane
             << flights[i].price << " руб" << endl;
    }
}

