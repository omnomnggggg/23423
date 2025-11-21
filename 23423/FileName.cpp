#include <iostream>

const int VAGONS = 18;
const int SEATS = 36;

void initEmpty(int train[VAGONS][SEATS]) {
    for (int i = 0; i < VAGONS; i++) {
        for (int j = 0; j < SEATS; j++) {
            train[i][j] = 0;
        }
    }
}

void initRandom(int train[VAGONS][SEATS]) {
    for (int i = 0; i < VAGONS; i++) {
        for (int j = 0; j < SEATS; j++) {
            train[i][j] = (i + j) % 3 == 0 ? 1 : 0;
        }
    }
}

void printTrain(int train[VAGONS][SEATS]) {
    std::cout << "   ";
    for (int j = 0; j < SEATS; j++) {
        std::cout << (j + 1 < 10 ? "0" : "") << j + 1 << " ";
    }
    std::cout << std::endl;

    for (int i = 0; i < VAGONS; i++) {
        std::cout << (i + 1 < 10 ? "0" : "") << i + 1 << " ";
        for (int j = 0; j < SEATS; j++) {
            std::cout << " " << (train[i][j] == 1 ? "X" : "_") << " ";
        }
        std::cout << std::endl;
    }
}

void bookSeat(int train[VAGONS][SEATS]) {
    int vag, seat;
    std::cout << "Вагон (1-18): ";
    std::cin >> vag;
    std::cout << "Место (1-36): ";
    std::cin >> seat;

    if (vag < 1 || vag > VAGONS || seat < 1 || seat > SEATS) {
        std::cout << "Ошибка! Неверный номер вагона или места." << std::endl;
        return;
    }

    if (train[vag - 1][seat - 1] == 1) {
        std::cout << "Место уже забронировано!" << std::endl;
    }
    else {
        train[vag - 1][seat - 1] = 1;
        std::cout << "Место забронировано!" << std::endl;
    }
}

void freeSeat(int train[VAGONS][SEATS]) {
    int vag, seat;
    std::cout << "Вагон (1-18): ";
    std::cin >> vag;
    std::cout << "Место (1-36): ";
    std::cin >> seat;

    if (vag < 1 || vag > VAGONS || seat < 1 || seat > SEATS) {
        std::cout << "Ошибка! Неверный номер вагона или места." << std::endl;
        return;
    }

    if (train[vag - 1][seat - 1] == 0) {
        std::cout << "Место уже свободно!" << std::endl;
    }
    else {
        train[vag - 1][seat - 1] = 0;
        std::cout << "Место освобождено!" << std::endl;
    }
}

int freeInVagon(int train[VAGONS][SEATS], int vag) {
    if (vag < 1 || vag > VAGONS) return -1;

    int count = 0;
    for (int j = 0; j < SEATS; j++) {
        if (train[vag - 1][j] == 0) {
            count++;
        }
    }
    return count;
}

int totalFree(int train[VAGONS][SEATS]) {
    int total = 0;
    for (int i = 0; i < VAGONS; i++) {
        for (int j = 0; j < SEATS; j++) {
            if (train[i][j] == 0) {
                total++;
            }
        }
    }
    return total;
}

void showMenu() {
    std::cout << "\n1. Показать схему поезда" << std::endl;
    std::cout << "2. Забронировать место" << std::endl;
    std::cout << "3. Освободить место" << std::endl;
    std::cout << "4. Свободные места в вагоне" << std::endl;
    std::cout << "5. Общее количество свободных мест" << std::endl;
    std::cout << "0. Выход" << std::endl;
    std::cout << "Выбор: ";
}

int main() {

    setlocale(LC_ALL, "ru");
    int train[VAGONS][SEATS];
    int choice;

    std::cout << "1. Случайное заполнение" << std::endl;
    std::cout << "2. Все места свободны" << std::endl;
    std::cout << "Выбор: ";
    std::cin >> choice;

    if (choice == 1) {
        initRandom(train);
        std::cout << "Поезд заполнен случайным образом." << std::endl;
    }
    else {
        initEmpty(train);
        std::cout << "Все места свободны." << std::endl;
    }

    do {
        showMenu();
        std::cin >> choice;

        switch (choice) {
        case 1:
            printTrain(train);
            break;
        case 2:
            bookSeat(train);
            break;
        case 3:
            freeSeat(train);
            break;
        case 4:
        {
            int vag;
            std::cout << "Вагон (1-18): ";
            std::cin >> vag;
            int free = freeInVagon(train, vag);
            if (free != -1) {
                std::cout << "Свободных мест в вагоне " << vag << ": " << free << std::endl;
            }
            else {
                std::cout << "Ошибка! Неверный номер вагона." << std::endl;
            }
        }
        break;
        case 5:
            std::cout << "Общее количество свободных мест: " << totalFree(train) << std::endl;
            break;
        case 0:
            std::cout << "Выход из программы." << std::endl;
            break;
        default:
            std::cout << "Ошибка! Неверный выбор." << std::endl;
        }
    } while (choice != 0);

    return 0;
}