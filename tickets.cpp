 #include "tickets.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

string trimSpaces(string s) {
    int len = s.size();
    int start = 0;
    while (start < len && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
        start++;
    }
    int end = len - 1;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r' || s[end] == '\n')) {
        end--;
    }
    if (start > end) {
        return "";
    }
    return s.substr(start, end - start + 1);
}

string toLowerRus(string s) {
    for (int i = 0; i < s.size(); i++) {
        unsigned char c = s[i];
        if (c >= 'A' && c <= 'Z') {
            s[i] = c + 32;
        } else if (c >= 192 && c <= 223) {
            s[i] = c + 32;
        } else if (c == 168) {
            s[i] = c + 16;
        }
    }
    return s;
}

bool isNumberStr(string s) {
    if (s == "") {
        return false;
    }
    for (int i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }
    return true;
}

void inputPassengerData(string& surname, string& phone) {
    while (true) {
        cout << "Введите вашу фамилию: ";
        surname = trimSpaces(readLineConsole());

        if (surname == "") {
            cout << "Фамилия не может быть пустой. Попробуйте ещё раз." << endl;
        } else if (surname.find(';') != string::npos) {
            cout << "Нельзя использовать символ ';'. Попробуйте ещё раз." << endl;
        } else {
            break;
        }
    }

    while (true) {
        cout << "Введите ваш номер телефона: ";
        phone = trimSpaces(readLineConsole());

        if (phone == "") {
            cout << "Телефон не может быть пустым. Попробуйте ещё раз." << endl;
        } else if (phone.find(';') != string::npos) {
            cout << "Нельзя использовать символ ';'. Попробуйте ещё раз." << endl;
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
    int orderCount = 0;
    ifstream in(filename);
    if (in.is_open()) {
        string line;
        while (getline(in, line)) {
            if (trimSpaces(line) != "") {
                orderCount++;
            }
        }
        in.close();
    }

    string seatsJoined = "";
    for (int i = 0; i < bookedSeats.size(); i++) {
        seatsJoined += bookedSeats[i];
        if (i + 1 < bookedSeats.size()) {
            seatsJoined += ",";
        }
    }

    int seatsCount = bookedSeats.size();

    Ticket ticket;
    ticket.orderId = orderCount + 1;
    ticket.surname = trimSpaces(surname);
    ticket.phone = trimSpaces(phone);
    ticket.flightId = flight.id;
    ticket.city = flight.city;
    ticket.day = flight.day;
    ticket.time = flight.time;
    ticket.seats = seatsJoined;
    ticket.totalPrice = flight.price * seatsCount;

    ofstream out(filename, ios::app);
    if (!out.is_open()) {
        cout << "Ошибка: не удалось записать билет в файл " << filename << endl;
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
    out.close();

    return ticket;
}

void printTicketReceipt(const Ticket& ticket) {
    cout << endl << "+------------------------------------------+" << endl;
    cout << "|         ЭЛЕКТРОННЫЙ БИЛЕТ №" << ticket.orderId << endl;
    cout << "+------------------------------------------+" << endl;
    cout << "| Пассажир: " << ticket.surname << endl;
    cout << "| Телефон:  " << ticket.phone << endl;
    cout << "| Рейс:     №" << ticket.flightId << " (" << ticket.city << ")" << endl;
    cout << "| Вылет:    " << ticket.day << ", " << ticket.time << endl;
    cout << "| Места:    " << ticket.seats << endl;
    cout << "| Итого:    " << ticket.totalPrice << " руб." << endl;
    cout << "+------------------------------------------+" << endl;
}

void findAndPrintUserTickets(const string& surname, const string& phone, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << endl << "По вашим данным купленных билетов не найдено (вы ещё ничего не покупали)." << endl;
        return;
    }

    string targetSurname = toLowerRus(trimSpaces(surname));
    string targetPhone = trimSpaces(phone);

    int foundCount = 0;
    string line;

    while (getline(file, line)) {
        line = trimSpaces(line);
        if (line == "") continue;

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

        orderStr = trimSpaces(orderStr);
        tSurname = trimSpaces(tSurname);
        tPhone = trimSpaces(tPhone);
        flightStr = trimSpaces(flightStr);
        city = trimSpaces(city);
        day = trimSpaces(day);
        time = trimSpaces(time);
        seats = trimSpaces(seats);
        priceStr = trimSpaces(priceStr);

        if (toLowerRus(tSurname) == targetSurname && tPhone == targetPhone) {
            if (isNumberStr(orderStr) && isNumberStr(flightStr) && isNumberStr(priceStr)) {
                Ticket t;
                t.orderId = stoi(orderStr);
                t.surname = tSurname;
                t.phone = tPhone;
                t.flightId = stoi(flightStr);
                t.city = city;
                t.day = day;
                t.time = time;
                t.seats = seats;
                t.totalPrice = stoi(priceStr);

                printTicketReceipt(t);
                foundCount++;
            }
        }
    }

    file.close();

    if (foundCount == 0) {
        cout << endl << "По вашим данным купленных билетов не найдено (вы ещё ничего не покупали)." << endl;
    } else {
        cout << endl << "Всего найдено билетов: " << foundCount << endl;
    }
}
