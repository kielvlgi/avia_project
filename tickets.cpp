#include "tickets.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

static string trimStr(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static string toLowerRus(const string& s) {
    string res = s;
    for (size_t i = 0; i < res.size(); i++) {
        unsigned char c = static_cast<unsigned char>(res[i]);
        if (c >= 'A' && c <= 'Z') {
            res[i] = static_cast<char>(c + 32);
        } else if (c >= 192 && c <= 223) {
            res[i] = static_cast<char>(c + 32);
        } else if (c == 168) {
            res[i] = static_cast<char>(184);
        }
    }
    return res;
}

void inputPassengerData(string& surname, string& phone) {
    while (true) {
        cout << "Введите вашу фамилию: ";
        surname = trimStr(readLineConsole());

        if (surname.empty()) {
            cout << "Фамилия не может быть пустой. Попробуйте ещё раз.\n";
        } else if (surname.find(';') != string::npos) {
            cout << "Нельзя использовать символ ';'. Попробуйте ещё раз.\n";
        } else {
            break;
        }
    }

    while (true) {
        cout << "Введите ваш номер телефона: ";
        phone = trimStr(readLineConsole());

        if (phone.empty()) {
            cout << "Телефон не может быть пустым. Попробуйте ещё раз.\n";
        } else if (phone.find(';') != string::npos) {
            cout << "Нельзя использовать символ ';'. Попробуйте ещё раз.\n";
        } else {
            break;
        }
    }
}

Ticket saveTicket(
    const string& surname,
    const string& phone,
    const Flight& flight,
    const vector<string>& bookedSeats,
    const string& filename
) {

    string path = getDataFilePath(filename);

    int orderCount = 0;
    ifstream in(path);
    if (in.is_open()) {
        string line;
        while (getline(in, line)) {
            if (!trimStr(line).empty()) {
                orderCount++;
            }
        }
        in.close();
    }

    string seatsJoined = "";
    for (size_t i = 0; i < bookedSeats.size(); i++) {
        seatsJoined += bookedSeats[i];
        if (i + 1 < bookedSeats.size()) {
            seatsJoined += ",";
        }
    }

    Ticket ticket;
    ticket.orderId = orderCount + 1;
    ticket.surname = trimStr(surname);
    ticket.phone = trimStr(phone);
    ticket.flightId = flight.id;
    ticket.city = flight.city;
    ticket.day = flight.day;
    ticket.time = flight.time;
    ticket.seats = seatsJoined;
    ticket.totalPrice = flight.price * static_cast<int>(bookedSeats.size());

    ofstream out(path, ios::app);
    if (!out.is_open()) {
        cout << "Ошибка: не удалось записать билет в файл " << path << "\n";
        return ticket;
    }

    out << ticket.orderId << ";"
        << ticket.surname << ";"
        << ticket.phone << ";"
        << ticket.flightId << ";"
        << ticket.city << ";"
        << ticket.day << ";"
        << ticket.time << ";"
        << ticket.seats << ";"
        << ticket.totalPrice << "\n";

    return ticket;
}

void printTicketReceipt(const Ticket& ticket) {
    cout << "\n+------------------------------------------+\n";
    cout << "|         ЭЛЕКТРОННЫЙ БИЛЕТ №" << ticket.orderId << "\n";
    cout << "+------------------------------------------+\n";
    cout << "| Пассажир: " << ticket.surname << "\n";
    cout << "| Телефон:  " << ticket.phone << "\n";
    cout << "| Рейс:     №" << ticket.flightId << " (" << ticket.city << ")\n";
    cout << "| Вылет:    " << ticket.day << ", " << ticket.time << "\n";
    cout << "| Места:    " << ticket.seats << "\n";
    cout << "| Итого:    " << ticket.totalPrice << " руб.\n";
    cout << "+------------------------------------------+\n";
}

void findAndPrintUserTickets(const string& surname, const string& phone, const string& filename) {
    string path = getDataFilePath(filename);
    ifstream file(path);
    if (!file.is_open()) {
        cout << "\nПо вашим данным купленных билетов не найдено (вы ещё ничего не покупали).\n";
        return;
    }

    string targetSurname = toLowerRus(trimStr(surname));
    string targetPhone = trimStr(phone);

    int foundCount = 0;
    string line;

    while (getline(file, line)) {
        line = trimStr(line);
        if (line.empty()) continue;

        stringstream ss(line);
        string orderStr, tSurname, tPhone, flightStr, city, day, time, seats, priceStr;

        if (!getline(ss, orderStr, ';')) continue;
        if (!getline(ss, tSurname, ';')) continue;
        if (!getline(ss, tPhone, ';')) continue;
        if (!getline(ss, flightStr, ';')) continue;
        if (!getline(ss, city, ';')) continue;
        if (!getline(ss, day, ';')) continue;
        if (!getline(ss, time, ';')) continue;
        if (!getline(ss, seats, ';')) continue;
        if (!getline(ss, priceStr, ';')) continue;

        if (toLowerRus(trimStr(tSurname)) == targetSurname && trimStr(tPhone) == targetPhone) {
            try {
                Ticket t;
                t.orderId = stoi(trimStr(orderStr));
                t.surname = trimStr(tSurname);
                t.phone = trimStr(tPhone);
                t.flightId = stoi(trimStr(flightStr));
                t.city = trimStr(city);
                t.day = trimStr(day);
                t.time = trimStr(time);
                t.seats = trimStr(seats);
                t.totalPrice = stoi(trimStr(priceStr));

                printTicketReceipt(t);
                foundCount++;
            } catch (...) {
                continue;
            }
        }
    }

    if (foundCount == 0) {
        cout << "\nПо вашим данным купленных билетов не найдено (вы ещё ничего не покупали).\n";
    } else {
        cout << "\nВсего найдено билетов: " << foundCount << "\n";
    }
}
