#include "planes.h"
#include <iostream>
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
    string seats = "";
    for (int i = 0; i < totalSeats; i++) {
        seats += '$';
    }
    return seats;
}

void drawCabin(int planeType, const string& seatsState) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    int defaultColor = 7;
    int freeColor = 10;
    int takenColor = 12;

    PlaneInfo p = getPlaneInfo(planeType);
    int seatsPerRow = p.leftSeats + p.rightSeats;
    int stateLen = seatsState.size();

    SetConsoleTextAttribute(hConsole, defaultColor);
    cout << "=== САЛОН САМОЛЁТА: " << p.name << " ===" << endl << endl;

    cout << "          ";
    for (int col = 0; col < p.leftSeats; col++) {
        char letter = 'A' + col;
        cout << " " << letter << " ";
    }
    cout << "     ";
    for (int col = 0; col < p.rightSeats; col++) {
        char letter = 'A' + p.leftSeats + col;
        cout << " " << letter << " ";
    }
    cout << endl;

    int freeCount = 0;

    for (int r = 0; r < p.rows; r++) {
        SetConsoleTextAttribute(hConsole, defaultColor);
        cout << "Ряд " << (r + 1) << ":  [ ";

        for (int col = 0; col < p.leftSeats; col++) {
            int idx = r * seatsPerRow + col;
            char seat = '$';
            if (idx < stateLen) {
                seat = seatsState[idx];
            }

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
            char seat = '$';
            if (idx < stateLen) {
                seat = seatsState[idx];
            }

            if (seat == '$') {
                freeCount++;
                SetConsoleTextAttribute(hConsole, freeColor);
            } else {
                SetConsoleTextAttribute(hConsole, takenColor);
            }
            cout << " " << seat << " ";
        }

        SetConsoleTextAttribute(hConsole, defaultColor);
        cout << " ]" << endl;
    }

    cout << endl << "Обозначения: ";
    SetConsoleTextAttribute(hConsole, freeColor);
    cout << "$";
    SetConsoleTextAttribute(hConsole, defaultColor);
    cout << " - свободно, ";
    SetConsoleTextAttribute(hConsole, takenColor);
    cout << "0";
    SetConsoleTextAttribute(hConsole, defaultColor);
    cout << " - куплено | Свободных мест: " << freeCount
         << " из " << (p.rows * seatsPerRow) << endl;
}

int seatCodeToIndex(int planeType, const string& seatCode) {
    int len = seatCode.size();
    int start = 0;
    while (start < len && (seatCode[start] == ' ' || seatCode[start] == '\t' || seatCode[start] == '\r' || seatCode[start] == '\n')) {
        start++;
    }

    int end = len - 1;
    while (end >= start && (seatCode[end] == ' ' || seatCode[end] == '\t' || seatCode[end] == '\r' || seatCode[end] == '\n')) {
        end--;
    }

    if (start > end) {
        return -1;
    }

    string code = seatCode.substr(start, end - start + 1);
    if (code.size() < 2) {
        return -1;
    }

    PlaneInfo p = getPlaneInfo(planeType);
    int seatsPerRow = p.leftSeats + p.rightSeats;

    char letter = code[code.size() - 1];
    if (letter >= 'a' && letter <= 'z') {
        letter = letter - 'a' + 'A';
    }

    int col = letter - 'A';
    if (col < 0 || col >= seatsPerRow) {
        return -1;
    }

    string rowStr = code.substr(0, code.size() - 1);
    if (rowStr.size() > 3) {
        return -1;
    }

    int rowNumber = 0;
    for (int i = 0; i < rowStr.size(); i++) {
        if (rowStr[i] < '0' || rowStr[i] > '9') {
            return -1;
        }
        rowNumber = rowNumber * 10 + (rowStr[i] - '0');
    }

    int row = rowNumber - 1;
    if (row < 0 || row >= p.rows) {
        return -1;
    }

    return row * seatsPerRow + col;
}
