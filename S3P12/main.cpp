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
        cout << "ID: " << id << endl;
        cout << "Имя: " << firstName << endl;
        cout << "Фамилия: " << lastName << endl;
        cout << "Должность: " << position << endl;
        cout << "Зарплата: " << salary << endl;
        cout << "Опыт работы: " << experience << " лет" << endl;
        cout << "Возраст: " << age << " лет" << endl;
        cout << "------------------------" << endl;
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

// Глобальные переменные для хранения объектов
Employee* singleEmployee = nullptr;        // Для одиночных объектов
Employee* employeesArray = nullptr;        // Для массива объектов
int arraySize = 0;

// Функции для работы с программой
void createDefaultObject();
void createParamObject();
void createArrayObjects();
void viewAndEditArray();
void processArray();
void displayAllObjects();

int main() {
    int choice;

    do {
        cout << "\n=== Система управления сотрудниками (КЛАССЫ) ===" << endl;
        cout << "1. Создать объект (конструктор по умолчанию)" << endl;
        cout << "2. Создать объект (конструктор с параметрами)" << endl;
        cout << "3. Создать массив объектов" << endl;
        cout << "4. Просмотр всех созданных объектов" << endl;
        cout << "5. Редактирование объектов" << endl;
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
                createArrayObjects();
                break;
            case 4:
                displayAllObjects();
                break;
            case 5:
                viewAndEditArray();
                break;
            case 6:
                processArray();
                break;
            case 0:
                cout << "Завершение работы..." << endl;
                // Освобождаем память
                delete singleEmployee;
                delete[] employeesArray;
                break;
            default:
                cout << "Неверный выбор!" << endl;
        }
    } while(choice != 0);

    return 0;
}

// 1. Создание объекта с помощью конструктора по умолчанию
void createDefaultObject() {
    cout << "\n=== Создание объекта (конструктор по умолчанию) ===" << endl;

    // Освобождаем предыдущий объект, если был
    delete singleEmployee;

    // Создаем новый объект
    singleEmployee = new Employee(); // Конструктор по умолчанию

    cout << "Объект создан с значениями по умолчанию:" << endl;
    singleEmployee->display();

    cout << "Хотите отредактировать? (y/n): ";
    char choice;
    cin >> choice;
    cin.ignore();

    if (choice == 'y' || choice == 'Y') {
        singleEmployee->editEmployee();
        cout << "\nИтоговые данные:" << endl;
        singleEmployee->display();
    }

    cout << "Объект сохранен в памяти!" << endl;
}

// 2. Создание объекта с помощью конструктора с параметрами
void createParamObject() {
    cout << "\n=== Создание объекта (конструктор с параметрами) ===" << endl;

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

    // Освобождаем предыдущий объект, если был
    delete singleEmployee;

    // Создаем объект через конструктор с параметрами
    singleEmployee = new Employee(id, fName, lName, pos, salary, exp, age);

    cout << "\nОбъект создан и сохранен:" << endl;
    singleEmployee->display();
}

// 3. Создание массива объектов
void createArrayObjects() {
    cout << "\n=== Создание массива объектов ===" << endl;

    if (employeesArray != nullptr) {
        delete[] employeesArray; // Освобождаем предыдущую память
    }

    cout << "Введите размер массива: ";
    cin >> arraySize;
    cin.ignore();

    if (arraySize <= 0) {
        cout << "Неверный размер массива!" << endl;
        return;
    }

    employeesArray = new Employee[arraySize];

    // Заполняем массив
    for (int i = 0; i < arraySize; i++) {
        cout << "\n--- Сотрудник " << (i + 1) << " ---" << endl;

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

        // Создаем объект в массиве через конструктор с параметрами
        employeesArray[i] = Employee(id, fName, lName, pos, salary, exp, age);
    }

    cout << "\nМассив из " << arraySize << " объектов создан и сохранен!" << endl;
}

// 4. Просмотр всех созданных объектов
void displayAllObjects() {
    cout << "\n=== Все созданные объекты ===" << endl;

    // Показываем одиночный объект
    if (singleEmployee != nullptr) {
        cout << "\n--- Одиночный объект ---" << endl;
        singleEmployee->display();
    } else {
        cout << "\nОдиночный объект не создан" << endl;
    }

    // Показываем массив объектов
    if (employeesArray != nullptr && arraySize > 0) {
        cout << "\n--- Массив объектов (" << arraySize << " шт.) ---" << endl;
        for (int i = 0; i < arraySize; i++) {
            cout << "[" << i << "] ";
            employeesArray[i].display();
        }
    } else {
        cout << "\nМассив объектов не создан" << endl;
    }
}

// 5. Редактирование объектов
void viewAndEditArray() {
    int choice;
    do {
        cout << "\n=== Редактирование объектов ===" << endl;
        cout << "1. Редактировать одиночный объект" << endl;
        cout << "2. Редактировать объект в массиве" << endl;
        cout << "0. Назад" << endl;
        cout << "Выберите действие: ";
        cin >> choice;
        cin.ignore();

        switch(choice) {
            case 1:
                if (singleEmployee != nullptr) {
                    cout << "\nТекущие данные одиночного объекта:" << endl;
                    singleEmployee->display();
                    singleEmployee->editEmployee();
                } else {
                    cout << "Одиночный объект не создан!" << endl;
                }
                break;
            case 2:
                if (employeesArray != nullptr && arraySize > 0) {
                    cout << "\nДоступные объекты в массиве (0-" << (arraySize-1) << "):" << endl;
                    for (int i = 0; i < arraySize; i++) {
                        cout << "[" << i << "] " << employeesArray[i].getFirstName()
                             << " " << employeesArray[i].getLastName() << endl;
                    }

                    int index;
                    cout << "Введите индекс объекта для редактирования: ";
                    cin >> index;
                    cin.ignore();

                    if (index >= 0 && index < arraySize) {
                        employeesArray[index].editEmployee();
                    } else {
                        cout << "Неверный индекс!" << endl;
                    }
                } else {
                    cout << "Массив объектов не создан!" << endl;
                }
                break;
            case 0:
                break;
            default:
                cout << "Неверный выбор!" << endl;
        }
    } while(choice != 0);
}

// 6. Обработка массива объектов (статистика)
void processArray() {
    if (employeesArray == nullptr || arraySize == 0) {
        cout << "Массив не создан или пуст!" << endl;
        return;
    }

    double totalSalary = 0;
    double maxSalary = employeesArray[0].getSalary();
    double minSalary = employeesArray[0].getSalary();
    int totalExperience = 0;
    double avgAge = 0;

    string highestPaid = employeesArray[0].getFirstName() + " " + employeesArray[0].getLastName();
    string mostExperienced = employeesArray[0].getFirstName() + " " + employeesArray[0].getLastName();
    int maxExperience = employeesArray[0].getExperience();

    for (int i = 0; i < arraySize; i++) {
        totalSalary += employeesArray[i].getSalary();
        totalExperience += employeesArray[i].getExperience();
        avgAge += employeesArray[i].getAge();

        if (employeesArray[i].getSalary() > maxSalary) {
            maxSalary = employeesArray[i].getSalary();
            highestPaid = employeesArray[i].getFirstName() + " " + employeesArray[i].getLastName();
        }

        if (employeesArray[i].getSalary() < minSalary) {
            minSalary = employeesArray[i].getSalary();
        }

        if (employeesArray[i].getExperience() > maxExperience) {
            maxExperience = employeesArray[i].getExperience();
            mostExperienced = employeesArray[i].getFirstName() + " " + employeesArray[i].getLastName();
        }
    }

    avgAge /= arraySize;

    cout << "\n=== Статистика по сотрудникам ===" << endl;
    cout << "Общее количество: " << arraySize << endl;
    cout << "Средняя зарплата: " << (totalSalary / arraySize) << endl;
    cout << "Максимальная зарплата: " << maxSalary << " (" << highestPaid << ")" << endl;
    cout << "Минимальная зарплата: " << minSalary << endl;
    cout << "Самый опытный: " << mostExperienced << " (" << maxExperience << " лет)" << endl;
    cout << "Средний возраст: " << avgAge << " лет" << endl;
    cout << "Общий опыт работы: " << totalExperience << " лет" << endl;
}
