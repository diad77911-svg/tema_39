#include <iostream>
#include <set>
#include <string>
#include <algorithm>
#include "Request.h"

struct CompareRequest {
    bool operator()(const Request& lhs, const Request& rhs) const {
        if (lhs.getDestination() != rhs.getDestination())
            return lhs.getDestination() < rhs.getDestination();
        return lhs.getDate() < rhs.getDate();
    }
};

using RequestMultiset = std::multiset<Request, CompareRequest>;

void addRequest(RequestMultiset& requests);
void deleteRequest(RequestMultiset& requests);
void showByDestination(const RequestMultiset& requests);
void countByDestAndDateRange(const RequestMultiset& requests);
void showAll(const RequestMultiset& requests);

int main() {
    RequestMultiset requests;
    int choice;

    do {
        std::cout << "\n===== Облік заявок на авіаквитки =====\n";
        std::cout << "1. Додати заявку\n";
        std::cout << "2. Видалити заявку (за номером)\n";
        std::cout << "3. Вивести заявки за пунктом призначення\n";
        std::cout << "4. Визначити кількість заявок за напрямком і проміжком дат\n";
        std::cout << "5. Вивести всі заявки\n";
        std::cout << "0. Вихід\n";
        std::cout << "Ваш вибір: ";
        std::cin >> choice;

        switch (choice) {
        case 1: addRequest(requests); break;
        case 2: deleteRequest(requests); break;
        case 3: showByDestination(requests); break;
        case 4: countByDestAndDateRange(requests); break;
        case 5: showAll(requests); break;
        case 0: std::cout << "Програма завершена.\n"; break;
        default: std::cout << "Невірний вибір. Спробуйте ще раз.\n";
        }
    } while (choice != 0);

    return 0;
}

void addRequest(RequestMultiset& requests) {
    std::string dest, passenger, date;
    std::cout << "Введіть пункт призначення: ";
    std::cin.ignore();
    std::getline(std::cin, dest);
    std::cout << "Введіть прізвище та ініціали: ";
    std::getline(std::cin, passenger);
    std::cout << "Введіть бажану дату вильоту (YYYY-MM-DD): ";
    std::getline(std::cin, date);

    Request newReq(dest, passenger, date);
    requests.insert(newReq);
    std::cout << "Заявку додано. Номер заявки: " << newReq.getId() << std::endl;
}

void deleteRequest(RequestMultiset& requests) {
    if (requests.empty()) {
        std::cout << "Список заявок порожній.\n";
        return;
    }
    int id;
    std::cout << "Введіть номер заявки для видалення: ";
    std::cin >> id;

    auto it = std::find_if(requests.begin(), requests.end(),
        [id](const Request& req) { return req.getId() == id; });
    if (it != requests.end()) {
        requests.erase(it);
        std::cout << "Заявку видалено.\n";
    }
    else {
        std::cout << "Заявку з таким номером не знайдено.\n";
    }
}

void showByDestination(const RequestMultiset& requests) {
    if (requests.empty()) {
        std::cout << "Список заявок порожній.\n";
        return;
    }
    std::string dest;
    std::cout << "Введіть пункт призначення: ";
    std::cin.ignore();
    std::getline(std::cin, dest);

    bool found = false;
    for (const auto& req : requests) {
        if (req.getDestination() == dest) {
            req.display();
            found = true;
        }
    }
    if (!found) {
        std::cout << "Немає заявок для пункту призначення \"" << dest << "\".\n";
    }
}

void countByDestAndDateRange(const RequestMultiset& requests) {
    if (requests.empty()) {
        std::cout << "Список заявок порожній.\n";
        return;
    }
    std::string dest, startDate, endDate;
    std::cout << "Введіть пункт призначення: ";
    std::cin.ignore();
    std::getline(std::cin, dest);
    std::cout << "Введіть початкову дату (YYYY-MM-DD): ";
    std::getline(std::cin, startDate);
    std::cout << "Введіть кінцеву дату (YYYY-MM-DD): ";
    std::getline(std::cin, endDate);

    int count = 0;
    for (const auto& req : requests) {
        if (req.getDestination() == dest && req.getDate() >= startDate && req.getDate() <= endDate) {
            ++count;
        }
    }
    std::cout << "Кількість заявок за напрямком \"" << dest
        << "\" у проміжку з " << startDate << " по " << endDate
        << ": " << count << std::endl;
}

void showAll(const RequestMultiset& requests) {
    if (requests.empty()) {
        std::cout << "Список заявок порожній.\n";
        return;
    }
    std::cout << "\n=== Усі заявки ===\n";
    for (const auto& req : requests) {
        req.display();
    }
}