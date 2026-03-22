#include <iostream>
#include <string>
using namespace std;

// Класс Flight (Полёт) для управления аэроклубом
class Flight {
protected:
    string pilotName;      // ФИО пилота
    string aircraftType;   // Тип воздушного судна
    int duration;          // Длительность полёта в минутах
    string status;         // Статус: запланирован / выполнен / отменён

public:
    // Конструктор по умолчанию
    Flight() {
        pilotName = "Не указан";
        aircraftType = "Не указан";
        duration = 0;
        status = "запланирован";
    }

    // Конструктор с параметрами
    Flight(string name, string type, int dur, string stat) {
        pilotName = name;
        aircraftType = type;
        if (dur >= 0) duration = dur;
        else duration = 0;
        if (stat == "запланирован" || stat == "выполнен" || stat == "отменён")
            status = stat;
        else
            status = "запланирован";
    }

    // Виртуальный деструктор
    virtual ~Flight() {
        cout << "Полёт пилота " << pilotName << " удалён из системы." << endl;
    }

    // Геттеры
    string getPilotName() { return pilotName; }
    string getStatus() { return status; }
    int getDuration() { return duration; }

    // Сеттеры с валидацией
    void setPilotName(string name) {
        if (name != "") pilotName = name;
        else cout << "Ошибка: имя не может быть пустым!" << endl;
    }

    void setDuration(int dur) {
        if (dur >= 0) duration = dur;
        else cout << "Ошибка: длительность не может быть отрицательной!" << endl;
    }

    // Обычный метод (общий для всех потомков)
    void completeFlight(int actualDuration) {
        if (status == "запланирован") {
            status = "выполнен";
            if (actualDuration >= 0) {
                duration = actualDuration;
                cout << "Полёт завершён. Длительность: " << duration << " мин." << endl;
            }
            else {
                cout << "Ошибка: некорректная длительность!" << endl;
            }
        }
        else {
            cout << "Ошибка: полёт нельзя завершить, так как он уже " << status << "!" << endl;
        }
    }

    // Обычный метод (общий для всех потомков)
    void cancelFlight() {
        if (status == "запланирован") {
            status = "отменён";
            cout << "Полёт отменён." << endl;
        }
        else {
            cout << "Ошибка: полёт нельзя отменить, так как он уже " << status << "!" << endl;
        }
    }

    // Виртуальный метод вывода информации
    virtual void printInfo() {
        cout << "Пилот: " << pilotName << endl;
        cout << "Тип судна: " << aircraftType << endl;
        cout << "Длительность: " << duration << " мин." << endl;
        cout << "Статус: " << status << endl;
    }

    // Чисто виртуальные методы (должны быть переопределены в потомках)
    virtual double calcCost() = 0;
    virtual string getFlightDescription() = 0;
};

// Класс TrainingFlight - учебный полёт с инструктором
class TrainingFlight : public Flight {
private:
    string instructorName;  // ФИО инструктора
    int exerciseNumber;     // Номер упражнения

public:
    // Конструктор
    TrainingFlight(string name, string type, int dur, string stat,
        string instructor, int exercise)
        : Flight(name, type, dur, stat) {
        instructorName = instructor;
        if (exercise >= 1 && exercise <= 50) {
            exerciseNumber = exercise;
        }
        else {
            exerciseNumber = 1;
        }
    }

    // Переопределение метода расчёта стоимости
    double calcCost() override {
        if (status == "отменён") return 0;

        double cost = duration * 50;  // 50 руб/минута
        cost += 2000;  // оплата инструктора

        // Доплата за сложность упражнения
        if (exerciseNumber > 40) cost += 3000;
        else if (exerciseNumber > 25) cost += 1500;
        else if (exerciseNumber > 10) cost += 500;

        return cost;
    }

    // Переопределение метода получения описания
    string getFlightDescription() override {
        return "Учебный полёт: пилот " + pilotName +
            ", инструктор " + instructorName +
            ", упражнение №" + to_string(exerciseNumber);
    }

    // Переопределение метода вывода информации
    void printInfo() override {
        Flight::printInfo();
        cout << "Инструктор: " << instructorName << endl;
        cout << "Упражнение: №" << exerciseNumber << endl;
        cout << "Стоимость: " << calcCost() << " руб." << endl;
        cout << "------------------------" << endl;
    }
};


// Класс RecreationalFlight - прогулочный полёт с пассажирами
class RecreationalFlight : public Flight {
private:
    int passengerCount;  // Количество пассажиров
    string route;        // Маршрут полёта

public:
    // Конструктор
    RecreationalFlight(string name, string type, int dur, string stat,
        int passengers, string rt)
        : Flight(name, type, dur, stat) {
        if (passengers >= 0 && passengers <= 10) {
            passengerCount = passengers;
        }
        else {
            passengerCount = 0;
        }
        route = rt;
        if (route == "") route = "Стандартный маршрут";
    }

    // Переопределение метода расчёта стоимости
    double calcCost() override {
        if (status == "отменён") return 0;

        double cost = duration * 80;  // 80 руб/минута

        // Доход от пассажиров
        double passengerIncome = passengerCount * 1500;
        if (passengerCount >= 5) passengerIncome *= 0.85;  // скидка 15%
        else if (passengerCount >= 3) passengerIncome *= 0.95;  // скидка 5%

        return cost + passengerIncome;
    }

    // Переопределение метода получения описания
    string getFlightDescription() override {
        return "Прогулочный полёт: пилот " + pilotName +
            ", маршрут " + route +
            ", пассажиров " + to_string(passengerCount);
    }

    // Переопределение метода вывода информации
    void printInfo() override {
        Flight::printInfo();
        cout << "Пассажиры: " << passengerCount << endl;
        cout << "Маршрут: " << route << endl;
        cout << "Стоимость: " << calcCost() << " руб." << endl;
        cout << "------------------------" << endl;
    }
};


int main() {
    setlocale(0, "Russian");

    // Создание массива указателей на базовый класс (4 элемента)
    Flight* flights[4];

    cout << "=== СОЗДАНИЕ ОБЪЕКТОВ ===" << endl << endl;

    // Заполнение массива объектами разных производных классов
    flights[0] = new TrainingFlight("Петров П.П.", "Cessna 172", 60, "запланирован",
        "Иванов И.И.", 5);

    flights[1] = new RecreationalFlight("Сидоров С.С.", "Robinson R44", 45, "запланирован",
        3, "Обзорный полёт");

    flights[2] = new TrainingFlight("Кузнецова А.А.", "Diamond DA40", 90, "запланирован",
        "Михайлов М.М.", 28);

    flights[3] = new RecreationalFlight("Васильев В.В.", "Cessna 182", 120, "запланирован",
        6, "Полёт к озеру");

    cout << endl;
    cout << "ВЫВОД ИНФОРМАЦИИ" << endl << endl;

    // Полиморфный вывод информации для всех объектов
    for (int i = 0; i < 4; i++) {
        cout << "Полёт " << i + 1 << ":" << endl;
        flights[i]->printInfo();
        cout << endl;
    }

    cout << "ВЫПОЛНЕНИЕ ОПЕРАЦИЙ" << endl << endl;

    // Демонстрация обычных методов
    cout << "1. Завершаем учебный полёт (Петров):" << endl;
    flights[0]->completeFlight(65);
    cout << endl;

    cout << "2. Отменяем прогулочный полёт (Сидоров):" << endl;
    flights[1]->cancelFlight();
    cout << endl;

    cout << "3. Завершаем учебный полёт (Кузнецова):" << endl;
    flights[2]->completeFlight(95);
    cout << endl;

    cout << "=== ПОЛИМОРФНЫЙ ВЫЗОВ МЕТОДОВ ===" << endl << endl;

    // Полиморфный вызов calcCost()
    cout << "Стоимость полётов:" << endl;
    for (int i = 0; i < 4; i++) {
        cout << flights[i]->getPilotName() << ": "
            << flights[i]->calcCost() << " руб." << endl;
    }
    cout << endl;

    // Полиморфный вызов getFlightDescription()
    cout << "Описания полётов:" << endl;
    for (int i = 0; i < 4; i++) {
        cout << flights[i]->getFlightDescription() << endl;
    }
    cout << endl;

    cout << "ИТОГОВАЯ ИНФОРМАЦИЯ" << endl << endl;

    // Вывод итоговой информации
    for (int i = 0; i < 4; i++) {
        cout << "Полёт " << i + 1 << ":" << endl;
        flights[i]->printInfo();
        cout << endl;
    }

    cout << "ОСВОБОЖДЕНИЕ ПАМЯТИ" << endl << endl;

    // Удаление объектов (виртуальный деструктор гарантирует корректное удаление)
    for (int i = 0; i < 4; i++) {
        delete flights[i];
    }

    return 0;
}