#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string>
#include <vector>

using namespace std;

string FLIGHTS_FILE = "data/flights.txt";
string SEATS_FILE   = "data/seats.txt";
string TICKETS_FILE = "data/tickets.txt";

HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);

void GoToXY(short x, short y) {
    SetConsoleCursorPosition(hStdOut, { x, y });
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

void menus() {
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
                break;

            case 1:
                break;

            case 2:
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

    menus();

    return 0;
}
