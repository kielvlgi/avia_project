#include "planes.h"
#include <iostream>
#include <cctype>
#include <windows.h>

using namespace std;

PlaneInfo getPlaneInfo(int planeType) {
    PlaneInfo info;
    info.type = planeType;

    if (planeType == 1) {
        info.name = "Малый (2+2)";
        info.rows = 4;
        info.leftSeats = 2;
        info.rightSeats = 2;
    } else if (planeType == 2) {
        info.name = "Средний (3+3)";
        info.rows = 6;
        info.leftSeats = 3;
        info.rightSeats = 3;
    } else if (planeType == 3) {
        info.name = "Комфорт (1+2)";
        info.rows = 5;
        info.leftSeats = 1;
        info.rightSeats = 2;
    } else {

        info.type = 1;
        info.name = "Малый (2+2)";
        info.rows = 4;
        info.leftSeats = 2;
        info.rightSeats = 2;
    }

    return info;
}

string createEmptySeats(int planeType) {
    PlaneInfo p = getPlaneInfo(planeType);
    int totalSeats = p.rows * (p.leftSeats + p.rightSeats);
    return string(totalSeats, '$');
}

void drawCabin(int planeType, const string& seatsState) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    int defaultColor = 7;
    int freeColor = 10;
    int takenColor = 12;

    PlaneInfo p = getPlaneInfo(planeType);
    int seatsPerRow = p.leftSeats + p.rightSeats;

    SetConsoleTextAttribute(hConsole, defaultColor);
    cout << "=== САЛОН САМОЛЁТА: " << p.name << " ===\n\n";

    cout << "          ";
    for (int col = 0; col < p.leftSeats; col++) {
        cout << " " << static_cast<char>('A' + col) << " ";
    }
    cout << "     ";
    for (int col = 0; col < p.rightSeats; col++) {
        cout << " " << static_cast<char>('A' + p.leftSeats + col) << " ";
    }
    cout << "\n";

    int freeCount = 0;

    for (int r = 0; r < p.rows; r++) {
        SetConsoleTextAttribute(hConsole, defaultColor);
        cout << "Ряд " << (r + 1) << ":  [ ";

        for (int col = 0; col < p.leftSeats; col++) {
            int idx = r * seatsPerRow + col;
            char seat = (idx < static_cast<int>(seatsState.size())) ? seatsState[idx] : '$';

            if (seat == '$') {
                freeCount++;
                SetConsoleTextAttribute(hConsole, freeColor);
            } else {
                SetConsoleTextAttribute(hConsole, takenColor);
            }
            cout << " " << seat << " ";
        }

        SetConsoleTextAttribute(hConsole, defaultColor);
        cout << " ] [ ";

        for (int col = 0; col < p.rightSeats; col++) {
            int idx = r * seatsPerRow + p.leftSeats + col;
            char seat = (idx < static_cast<int>(seatsState.size())) ? seatsState[idx] : '$';

            if (seat == '$') {
                freeCount++;
                SetConsoleTextAttribute(hConsole, freeColor);
            } else {
                SetConsoleTextAttribute(hConsole, takenColor);
            }
            cout << " " << seat << " ";
        }

        SetConsoleTextAttribute(hConsole, defaultColor);
        cout << " ]\n";
    }

    cout << "\nОбозначения: ";
    SetConsoleTextAttribute(hConsole, freeColor);
    cout << "$";
    SetConsoleTextAttribute(hConsole, defaultColor);
    cout << " - свободно, ";
    SetConsoleTextAttribute(hConsole, takenColor);
    cout << "0";
    SetConsoleTextAttribute(hConsole, defaultColor);
    cout << " - куплено | Свободных мест: " << freeCount
         << " из " << (p.rows * seatsPerRow) << "\n";
}

int seatCodeToIndex(int planeType, const string& seatCode) {

    size_t start = seatCode.find_first_not_of(" \t\r\n");
    if (start == string::npos) return -1;
    size_t end = seatCode.find_last_not_of(" \t\r\n");
    string code = seatCode.substr(start, end - start + 1);

    if (code.size() < 2) return -1;

    PlaneInfo p = getPlaneInfo(planeType);
    int seatsPerRow = p.leftSeats + p.rightSeats;

    char letter = static_cast<char>(toupper(static_cast<unsigned char>(code.back())));
    int col = letter - 'A';
    if (col < 0 || col >= seatsPerRow) return -1;

    string rowStr = code.substr(0, code.size() - 1);
    for (size_t i = 0; i < rowStr.size(); i++) {
        if (!isdigit(static_cast<unsigned char>(rowStr[i]))) {
            return -1;
        }
    }

    int rowNumber = 0;
    try {
        rowNumber = stoi(rowStr);
    } catch (...) {
        return -1;
    }

    int row = rowNumber - 1;
    if (row < 0 || row >= p.rows) return -1;

    return row * seatsPerRow + col;
}
