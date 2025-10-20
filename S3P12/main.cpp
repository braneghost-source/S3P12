#include <iostream>
#include <string>
#include <limits>

using namespace std;

class Employee {
private:
    int id;
    string firstName;
    string lastName;
    string position;
    double salary;
    int experience;
    int age;

public:
    // Конструктор по умолчанию
    Employee() : id(0), salary(0.0), experience(0), age(0) {
        firstName = "";
        lastName = "";
        position = "";
    }

    // Конструктор с параметрами
    Employee(int empId, string fName, string lName, string pos,
             double sal, int exp, int empAge)
        : id(empId), firstName(fName), lastName(lName), position(pos),
          salary(sal), experience(exp), age(empAge) {}

    // Методы для просмотра свойств (геттеры)
    int getId() const { return id; }
    string getFirstName() const { return firstName; }
    string getLastName() const { return lastName; }
    string getPosition() const { return position; }
    double getSalary() const { return salary; }
    int getExperience() const { return experience; }
    int getAge() const { return age; }

    // Методы для редактирования свойств (сеттеры)
    void setId(int newId) { id = newId; }
    void setFirstName(const string& fName) { firstName = fName; }
    void setLastName(const string& lName) { lastName = lName; }
    void setPosition(const string& pos) { position = pos; }
    void setSalary(double sal) { salary = sal; }
    void setExperience(int exp) { experience = exp; }
    void setAge(int empAge) { age = empAge; }

    // Метод для отображения информации о сотруднике
    void display() const {
        cout << "ID: " << id << "\t";
        cout << "Имя: " << firstName << "\t";
        cout << "Фамилия: " << lastName << "\t";
        cout << "Должность: " << position << "\t";
        cout << "Зарплата: " << salary << "\t";
        cout << "Опыт: " << experience << " лет\t";
        cout << "Возраст: " << age << " лет" << endl;
    }

    // Метод для редактирования всех полей
    void editEmployee() {
        cout << "\n=== Редактирование сотрудника ===" << endl;

        cout << "Текущее имя (" << firstName << "): ";
        string input;
        getline(cin, input);
        if (!input.empty()) firstName = input;

        cout << "Текущая фамилия (" << lastName << "): ";
        getline(cin, input);
        if (!input.empty()) lastName = input;

        cout << "Текущая должность (" << position << "): ";
        getline(cin, input);
        if (!input.empty()) position = input;

        cout << "Текущая зарплата (" << salary << "): ";
        getline(cin, input);
        if (!input.empty()) salary = stod(input);

        cout << "Текущий опыт (" << experience << "): ";
        getline(cin, input);
        if (!input.empty()) experience = stoi(input);

        cout << "Текущий возраст (" << age << "): ";
        getline(cin, input);
        if (!input.empty()) age = stoi(input);

        cout << "Данные обновлены!" << endl;
    }
};

// Глобальные переменные для единого массива
Employee** employees = nullptr;  // Массив указателей на Employee
int employeeCount = 0;           // Текущее количество сотрудников
int arrayCapacity = 10;          // Вместимость массива

// Функции для работы с программой
void createDefaultObject();
void createParamObject();
void addMultipleObjects();
void displayAllObjects();
void editObject();
void processArray();
void resizeArray();

int main() {
    // Инициализация массива
    employees = new Employee*[arrayCapacity];
    for(int i = 0; i < arrayCapacity; i++) {
        employees[i] = nullptr;
    }

    int choice;

    do {
        cout << "\n=== Система управления сотрудниками (ЕДИНЫЙ МАССИВ) ===" << endl;
        cout << "1. Создать объект (конструктор по умолчанию)" << endl;
        cout << "2. Создать объект (конструктор с параметрами)" << endl;
        cout << "3. Добавить несколько объектов" << endl;
        cout << "4. Просмотр всех объектов" << endl;
        cout << "5. Редактирование объекта" << endl;
        cout << "6. Обработка массива (статистика)" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите действие: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch(choice) {
            case 1:
                createDefaultObject();
                break;
            case 2:
                createParamObject();
                break;
            case 3:
                addMultipleObjects();
                break;
            case 4:
                displayAllObjects();
                break;
            case 5:
                editObject();
                break;
            case 6:
                processArray();
                break;
            case 0:
                cout << "Завершение работы..." << endl;
                break;
            default:
                cout << "Неверный выбор!" << endl;
        }
    } while(choice != 0);

    // Освобождение памяти
    for(int i = 0; i < employeeCount; i++) {
        delete employees[i];
    }
    delete[] employees;

    return 0;
}

// Увеличение размера массива при необходимости
void resizeArray() {
    if(employeeCount < arrayCapacity) {
        return;
    }

    int newCapacity = arrayCapacity * 2;
    Employee** newArray = new Employee*[newCapacity];

    // Копируем существующие указатели
    for(int i = 0; i < employeeCount; i++) {
        newArray[i] = employees[i];
    }

    // Инициализируем оставшиеся элементы как nullptr
    for(int i = employeeCount; i < newCapacity; i++) {
        newArray[i] = nullptr;
    }

    delete[] employees;
    employees = newArray;
    arrayCapacity = newCapacity;

    cout << "Массив увеличен до " << arrayCapacity << " элементов." << endl;
}

// 1. Создание объекта с помощью конструктора по умолчанию
void createDefaultObject() {
    cout << "\n=== Создание объекта (конструктор по умолчанию) ===" << endl;

    // Проверяем, нужно ли увеличить массив
    resizeArray();

    // Создаем новый объект через конструктор по умолчанию
    employees[employeeCount] = new Employee();

    cout << "Объект создан с значениями по умолчанию:" << endl;
    employees[employeeCount]->display();

    cout << "Хотите отредактировать? (y/n): ";
    char choice;
    cin >> choice;
    cin.ignore();

    if (choice == 'y' || choice == 'Y') {
        employees[employeeCount]->editEmployee();
        cout << "\nИтоговые данные:" << endl;
        employees[employeeCount]->display();
    }

    employeeCount++;
    cout << "Объект добавлен в массив! Всего объектов: " << employeeCount << endl;
}

// 2. Создание объекта с помощью конструктора с параметрами
void createParamObject() {
    cout << "\n=== Создание объекта (конструктор с параметрами) ===" << endl;

    // Проверяем, нужно ли увеличить массив
    resizeArray();

    int id, exp, age;
    double salary;
    string fName, lName, pos;

    cout << "Введите ID: ";
    cin >> id;
    cin.ignore();

    cout << "Введите имя: ";
    getline(cin, fName);

    cout << "Введите фамилию: ";
    getline(cin, lName);

    cout << "Введите должность: ";
    getline(cin, pos);

    cout << "Введите зарплату: ";
    cin >> salary;

    cout << "Введите опыт работы: ";
    cin >> exp;

    cout << "Введите возраст: ";
    cin >> age;
    cin.ignore();

    // Создаем объект через конструктор с параметрами
    employees[employeeCount] = new Employee(id, fName, lName, pos, salary, exp, age);

    cout << "\nОбъект создан и добавлен в массив:" << endl;
    employees[employeeCount]->display();

    employeeCount++;
    cout << "Всего объектов в массиве: " << employeeCount << endl;
}

// 3. Добавление нескольких объектов
void addMultipleObjects() {
    cout << "\n=== Добавление нескольких объектов ===" << endl;

    int count;
    cout << "Сколько объектов добавить? ";
    cin >> count;
    cin.ignore();

    if (count <= 0) {
        cout << "Неверное количество!" << endl;
        return;
    }

    for (int i = 0; i < count; i++) {
        cout << "\n--- Объект " << (i + 1) << " ---" << endl;

        // Проверяем, нужно ли увеличить массив
        resizeArray();

        int id, exp, age;
        double salary;
        string fName, lName, pos;

        cout << "Введите ID: ";
        cin >> id;
        cin.ignore();

        cout << "Введите имя: ";
        getline(cin, fName);

        cout << "Введите фамилию: ";
        getline(cin, lName);

        cout << "Введите должность: ";
        getline(cin, pos);

        cout << "Введите зарплату: ";
        cin >> salary;

        cout << "Введите опыт работы: ";
        cin >> exp;

        cout << "Введите возраст: ";
        cin >> age;
        cin.ignore();

        // Создаем объект через конструктор с параметрами
        employees[employeeCount] = new Employee(id, fName, lName, pos, salary, exp, age);
        employeeCount++;
    }

    cout << "\nДобавлено " << count << " объектов. Всего в массиве: " << employeeCount << endl;
}

// 4. Просмотр всех объектов
void displayAllObjects() {
    if (employeeCount == 0) {
        cout << "Массив пуст!" << endl;
        return;
    }

    cout << "\n=== Все объекты в массиве (" << employeeCount << " шт.) ===" << endl;
    cout << "Индекс\tID\tИмя\tФамилия\tДолжность\tЗарплата\tОпыт\tВозраст" << endl;
    cout << "----------------------------------------------------------------" << endl;

    for (int i = 0; i < employeeCount; i++) {
        cout << "[" << i << "]\t";
        employees[i]->display();
    }
}

// 5. Редактирование объекта
void editObject() {
    if (employeeCount == 0) {
        cout << "Массив пуст!" << endl;
        return;
    }

    displayAllObjects();

    int index;
    cout << "\nВведите индекс объекта для редактирования (0-" << (employeeCount-1) << "): ";
    cin >> index;
    cin.ignore();

    if (index < 0 || index >= employeeCount) {
        cout << "Неверный индекс!" << endl;
        return;
    }

    cout << "\nТекущие данные объекта:" << endl;
    employees[index]->display();
    employees[index]->editEmployee();

    cout << "\nОбновленные данные:" << endl;
    employees[index]->display();
}

// 6. Обработка массива объектов (статистика)
void processArray() {
    if (employeeCount == 0) {
        cout << "Массив пуст!" << endl;
        return;
    }

    double totalSalary = 0;
    double maxSalary = employees[0]->getSalary();
    double minSalary = employees[0]->getSalary();
    int totalExperience = 0;
    double avgAge = 0;

    string highestPaid = employees[0]->getFirstName() + " " + employees[0]->getLastName();
    string mostExperienced = employees[0]->getFirstName() + " " + employees[0]->getLastName();
    int maxExperience = employees[0]->getExperience();

    for (int i = 0; i < employeeCount; i++) {
        totalSalary += employees[i]->getSalary();
        totalExperience += employees[i]->getExperience();
        avgAge += employees[i]->getAge();

        if (employees[i]->getSalary() > maxSalary) {
            maxSalary = employees[i]->getSalary();
            highestPaid = employees[i]->getFirstName() + " " + employees[i]->getLastName();
        }

        if (employees[i]->getSalary() < minSalary) {
            minSalary = employees[i]->getSalary();
        }

        if (employees[i]->getExperience() > maxExperience) {
            maxExperience = employees[i]->getExperience();
            mostExperienced = employees[i]->getFirstName() + " " + employees[i]->getLastName();
        }
    }

    avgAge /= employeeCount;

    cout << "\n=== Статистика по массиву ===" << endl;
    cout << "Общее количество объектов: " << employeeCount << endl;
    cout << "Средняя зарплата: " << (totalSalary / employeeCount) << endl;
    cout << "Максимальная зарплата: " << maxSalary << " (" << highestPaid << ")" << endl;
    cout << "Минимальная зарплата: " << minSalary << endl;
    cout << "Самый опытный: " << mostExperienced << " (" << maxExperience << " лет)" << endl;
    cout << "Средний возраст: " << avgAge << " лет" << endl;
    cout << "Общий опыт работы: " << totalExperience << " лет" << endl;
}
