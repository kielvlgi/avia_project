#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string>
#include <vector>

#include "types.h"
#include "flights.h"
#include "planes.h"
#include "booking.h"
#include "tickets.h"

using namespace std;

string FLIGHTS_FILE = "data/flights.txt";
string SEATS_FILE   = "data/seats.txt";
string TICKETS_FILE = "data/tickets.txt";

HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);

void GoToXY(short x, short y) {
    SetConsoleCursorPosition(hStdOut, { x, y });
}

bool isNumber(string s) {
    if (s.size() == 0 || s.size() > 9) {
        return false;
    }
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }
    return true;
}

void showAllFlights(const vector<Flight>& flights) {
    cout << "=== ДОСТУПНЫЕ НАПРАВЛЕНИЯ ===\n";
    vector<string> cities = getCities(flights);

    if (cities.size() == 0) {
        cout << "Список направлений пуст.\n";
    } else {
        for (int i = 0; i < (int)cities.size(); i++) {
            cout << "  " << i + 1 << ". " << cities[i] << "\n";
        }
    }

    cout << "\n=== РАСПИСАНИЕ ВСЕХ РЕЙСОВ ===\n";
    printFlights(flights);
}

void buyTicket(const vector<Flight>& flights) {
    cout << "=== ПОКУПКА АВИАБИЛЕТА ===\n\n";

    vector<string> cities = getCities(flights);
    if (cities.size() == 0) {
        cout << "Список рейсов пуст.\n";
        return;
    }

    cout << "Доступные направления:\n";
    for (int i = 0; i < (int)cities.size(); i++) {
        cout << "  " << i + 1 << ". " << cities[i] << "\n";
    }

    cout << "\nВведите название города (или номер 1-" << cities.size() << "): ";
    string cityInput = readLineConsole();

    string city = cityInput;
    if (isNumber(cityInput)) {
        int num = stoi(cityInput);
        if (num >= 1 && num <= (int)cities.size()) {
            city = cities[num - 1];
        }
    }

    vector<Flight> found = findFlightsByCity(flights, city);
    if (found.size() == 0) {
        cout << "\nРейсов в город \"" << city << "\" не найдено.\n";
        return;
    }

    cout << "\nНайденные рейсы в город " << found[0].city << ":\n";
    printFlights(found);

    Flight chosen;
    bool flightSelected = false;

    while (!flightSelected) {
        cout << "\nВведите ID нужного рейса (или 0 для отмены): ";
        string idInput = readLineConsole();

        if (!isNumber(idInput)) {
            cout << "Ошибка: введите числовой ID рейса.\n";
            continue;
        }

        int chosenId = stoi(idInput);
        if (chosenId == 0) {
            cout << "Покупка отменена.\n";
            return;
        }

        for (int i = 0; i < (int)found.size(); i++) {
            if (found[i].id == chosenId) {
                chosen = found[i];
                flightSelected = true;
                break;
            }
        }

        if (!flightSelected) {
            cout << "Рейса с таким ID нет в списке выше. Попробуйте ещё раз.\n";
        }
    }

    string seats = loadSeats(chosen.id, chosen.planeType, SEATS_FILE);
    vector<string> booked = selectAndBookSeats(chosen.planeType, seats);

    if (booked.size() == 0) {
        cout << "\nВы не выбрали ни одного места. Покупка отменена.\n";
        return;
    }

    system("cls");
    cout << "=== ОФОРМЛЕНИЕ БИЛЕТА ===\n";
    cout << "Рейс №" << chosen.id << " (" << chosen.city << ", "
         << chosen.day << " " << chosen.time << ")\n";
    cout << "Выбрано мест: " << booked.size()
         << " | К оплате: " << chosen.price * (int)booked.size() << " руб.\n\n";

    string surname, phone;
    inputPassengerData(surname, phone);

    saveSeats(chosen.id, seats, SEATS_FILE);
    Ticket ticket = saveTicket(surname, phone, chosen, booked, TICKETS_FILE);

    cout << "\nПокупка успешно оформлена! Ваш билет:\n";
    printTicketReceipt(ticket);
}

void showMyTickets() {
    cout << "=== ПОИСК МОИХ БИЛЕТОВ ===\n\n";
    string surname, phone;
    inputPassengerData(surname, phone);
    findAndPrintUserTickets(surname, phone, TICKETS_FILE);
}

void drawMainMenu(const vector<string>& menu, int pos, int menu_color, int active_color) {
    SetConsoleTextAttribute(hStdOut, menu_color);
    GoToXY(0, 0);
    cout << "=== СИСТЕМА ПОКУПКИ АВИАБИЛЕТОВ (стрелки Вверх/Вниз + Enter или цифры 1-3, 0) ===";

    for (int i = 0; i < (int)menu.size(); i++) {
        if (i == pos) {
            SetConsoleTextAttribute(hStdOut, active_color);
        } else {
            SetConsoleTextAttribute(hStdOut, menu_color);
        }
        GoToXY(0, 2 + i);
        cout << menu[i];
    }
    SetConsoleTextAttribute(hStdOut, menu_color);
}

void menus(const vector<Flight>& flights) {
    int menu_color = 7;
    int active_color = 10;

    vector<string> menu = {
        "1. Посмотреть все направления и рейсы",
        "2. Найти рейс по городу и купить билет",
        "3. Посмотреть мои купленные билеты",
        "0. Выход"
    };

    int ch;
    int pos = 0;

    system("cls");
    drawMainMenu(menu, pos, menu_color, active_color);

    bool running = true;

    while (running) {
        ch = _getch();

        if (ch == 0 || ch == 224) {
            ch = _getch();

            SetConsoleTextAttribute(hStdOut, menu_color);
            GoToXY(0, 2 + pos);
            cout << menu[pos];

            switch (ch) {
            case 72:
                pos--;
                if (pos < 0) pos = (int)menu.size() - 1;
                break;

            case 80:
                pos++;
                if (pos >= (int)menu.size()) pos = 0;
                break;
            }

            SetConsoleTextAttribute(hStdOut, active_color);
            GoToXY(0, 2 + pos);
            cout << menu[pos];
            continue;
        }

        bool activated = false;
        if (ch == 13) {
            activated = true;
        } else if (ch == '1') {
            pos = 0;
            activated = true;
        } else if (ch == '2') {
            pos = 1;
            activated = true;
        } else if (ch == '3') {
            pos = 2;
            activated = true;
        } else if (ch == '0') {
            pos = 3;
            activated = true;
        }

        if (activated) {
            SetConsoleTextAttribute(hStdOut, menu_color);
            system("cls");

            switch (pos) {
            case 0:
                showAllFlights(flights);
                break;

            case 1:
                buyTicket(flights);
                break;

            case 2:
                showMyTickets();
                break;

            case 3:
                cout << "ВЫХОД ИЗ ПРОГРАММЫ. До свидания!\n";
                running = false;
                break;

            default:
                cout << "ОШИБКА!! Выбран неверный пункт программы\n";
                break;
            }

            if (running) {
                cout << "\n\nНажмите Enter, чтобы вернуться в меню...";
                while (_getch() != 13);
                system("cls");
                drawMainMenu(menu, pos, menu_color, active_color);
            }
        }
    }
}

int main() {

    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<Flight> flights = loadFlights(FLIGHTS_FILE);
    menus(flights);

    return 0;
}
