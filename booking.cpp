#include "booking.h"
#include "planes.h"
#include "types.h"
#include <iostream>
#include <fstream>
#include <cstdlib>

using namespace std;

string stripSpaces(string s) {
    int len = s.size();
    int left = 0;
    while (left < len && (s[left] == ' ' || s[left] == '\t' || s[left] == '\r' || s[left] == '\n')) {
        left++;
    }
    int right = len - 1;
    while (right >= left && (s[right] == ' ' || s[right] == '\t' || s[right] == '\r' || s[right] == '\n')) {
        right--;
    }
    if (left > right) {
        return "";
    }
    return s.substr(left, right - left + 1);
}

string makeUpperCode(string code) {
    string s = stripSpaces(code);
    for (int i = 0; i < s.size(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - 'a' + 'A';
        }
    }
    return s;
}

string loadSeats(int flightId, int planeType, const string& filename) {
    string emptySeats = createEmptySeats(planeType);

    ifstream file(filename);
    if (!file.is_open()) {
        return emptySeats;
    }

    string targetId = to_string(flightId);
    string line;
    while (getline(file, line)) {
        line = stripSpaces(line);
        if (line == "") continue;

        if (line.find(';') == string::npos) continue;
        int sep = line.find(';');

        string idStr = stripSpaces(line.substr(0, sep));
        string seatsStr = stripSpaces(line.substr(sep + 1));

        if (idStr == targetId && seatsStr.size() == emptySeats.size()) {
            file.close();
            return seatsStr;
        }
    }

    file.close();
    return emptySeats;
}

void saveSeats(int flightId, const string& seatsState, const string& filename) {
    vector<string> lines;
    string targetId = to_string(flightId);
    bool updated = false;

    ifstream in(filename);
    if (in.is_open()) {
        string line;
        while (getline(in, line)) {
            line = stripSpaces(line);
            if (line == "") continue;

            if (line.find(';') != string::npos) {
                int sep = line.find(';');
                string idStr = stripSpaces(line.substr(0, sep));
                if (idStr == targetId) {
                    lines.push_back(targetId + ";" + seatsState);
                    updated = true;
                    continue;
                }
            }
            lines.push_back(line);
        }
        in.close();
    }

    if (updated == false) {
        lines.push_back(targetId + ";" + seatsState);
    }

    ofstream out(filename);
    if (!out.is_open()) {
        cout << "Ошибка: не удалось сохранить файл " << filename << "\n";
        return;
    }

    for (int i = 0; i < lines.size(); i++) {
        out << lines[i] << "\n";
    }
    out.close();
}

vector<string> selectAndBookSeats(int planeType, string& seatsState) {
    vector<string> bookedSeats;
    string tempSeats = seatsState;
    string message = "";

    while (true) {
        system("cls");
        drawCabin(planeType, tempSeats);

        if (bookedSeats.size() > 0) {
            cout << "\nВыбранные вами места: ";
            for (int i = 0; i < bookedSeats.size(); i++) {
                cout << bookedSeats[i];
                if (i + 1 < bookedSeats.size()) {
                    cout << ", ";
                }
            }
            cout << "\n";
        }

        if (message != "") {
            cout << "\n>> " << message << "\n";
        }

        bool hasFree = false;
        for (int i = 0; i < tempSeats.size(); i++) {
            if (tempSeats[i] == '$') {
                hasFree = true;
                break;
            }
        }
        if (hasFree == false) {
            cout << "\nВсе места в самолёте заняты!\n";
            break;
        }

        cout << "\nВведите код места (например, 1A) или 0 для завершения выбора: ";
        string input = readLineConsole();
        input = makeUpperCode(input);

        if (input == "0") {
            break;
        }

        int idx = seatCodeToIndex(planeType, input);
        if (idx == -1) {
            message = "Ошибка: места '" + input + "' нет в этом самолёте! Пример ввода: 1A, 2B.";
            continue;
        }

        if (tempSeats[idx] == '0') {
            message = "Ошибка: место " + input + " уже куплено! Выберите другое.";
            continue;
        }

        tempSeats[idx] = '0';
        bookedSeats.push_back(input);
        message = "Место " + input + " добавлено в ваш заказ! Можете выбрать ещё или ввести 0.";
    }

    if (bookedSeats.size() > 0) {
        seatsState = tempSeats;
    }

    return bookedSeats;
}
