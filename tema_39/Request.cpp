#include "Request.h"
#include <iostream>

int Request::nextId = 1;

Request::Request(const std::string& dest, const std::string& pass, const std::string& dt)
    : destination(dest), passenger(pass), date(dt) {
    id = nextId++;
}

int Request::getId() const {
    return id;
}

std::string Request::getDestination() const {
    return destination;
}

std::string Request::getPassenger() const {
    return passenger;
}

std::string Request::getDate() const {
    return date;
}

void Request::resetCounter() {
    nextId = 1;
}

void Request::display() const {
    std::cout << "Номер заявки: " << id
        << ", Призначення: " << destination
        << ", Пасажир: " << passenger
        << ", Дата: " << date << std::endl;
}