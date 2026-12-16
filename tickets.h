#pragma once
#include <string>
#include <vector>
#include "types.h"

void inputPassengerData(std::string& surname, std::string& phone);

Ticket saveTicket(
    const std::string& surname,
    const std::string& phone,
    const Flight& flight,
    const std::vector<std::string>& bookedSeats,
    const std::string& filename
);

void printTicketReceipt(const Ticket& ticket);

void findAndPrintUserTickets(
    const std::string& surname,
    const std::string& phone,
    const std::string& filename
);
