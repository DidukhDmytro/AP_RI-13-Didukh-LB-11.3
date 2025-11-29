#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

struct Employee {
    string surname;
    string initials;
    string position;
    int hireYear;
    double salary;
};


void showMenu();
void createFile(const string &filename);
void addEmployee(const string &filename);
void viewAllEmployees(const string &filename);
bool findEmployee(const string &filename, const string &surname, Employee &result);
void printEmployee(const Employee &e);
void waitForEnter();



int main() {
    string filename;

    cout << "Введіть ім'я файлу: ";
    cin >> filename;

    int choice;

    do {
        showMenu();
        cout << "Ваш вибір: ";

        while (!(cin >> choice)) {
            cout << "Помилка! Введіть число: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
            case 1:
                createFile(filename);
                break;
            case 2:
                addEmployee(filename);
                break;
            case 3:
                viewAllEmployees(filename);
                break;
            case 4: {
                string surname;
                cout << "Введіть прізвище для пошуку: ";
                cin >> surname;
                Employee e;

                if (findEmployee(filename, surname, e)) {
                    cout << "Знайдено службовця:\n";
                    printEmployee(e);
                } else {
                    cout << "Службовця з таким прізвищем не знайдено.\n";
                }
                waitForEnter();
                break;
            }
            case 0:
                cout << "Вихід з програми...\n";
                break;

            default:
                cout << "Невірний пункт меню!\n";
        }

    } while (choice != 0);

    return 0;
}



void showMenu() {
    cout << "\n====== М Е Н Ю ======\n";
    cout << "1. Створити файл (очистити/перезаписати)\n";
    cout << "2. Додати службовця\n";
    cout << "3. Переглянути весь список\n";
    cout << "4. Пошук службовця за прізвищем\n";
    cout << "0. Вихід\n";
    cout << "=====================\n";
}

void createFile(const string &filename) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        cout << "Помилка створення файлу!\n";
        return;
    }

    cout << "Файл успішно створено.\n";
    fout.close();
    waitForEnter();
}

void addEmployee(const string &filename) {
    ofstream fout(filename, ios::app);
    if (!fout.is_open()) {
        cout << "Помилка відкриття файлу!\n";
        return;
    }

    Employee e;

    cout << "Введіть прізвище: ";
    cin >> e.surname;
    cout << "Введіть ініціали (наприклад, A.B.): ";
    cin >> e.initials;
    cout << "Введіть посаду: ";
    cin >> e.position;
    cout << "Введіть рік прийому: ";
    cin >> e.hireYear;
    cout << "Введіть оклад: ";
    cin >> e.salary;

    fout << e.surname << " "
         << e.initials << " "
         << e.position << " "
         << e.hireYear << " "
         << e.salary << endl;

    cout << "Службовця додано!\n";

    fout.close();
    waitForEnter();
}

void viewAllEmployees(const string &filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Помилка відкриття файлу!\n";
        return;
    }

    Employee e;
    cout << "\n===== СПИСОК СЛУЖБОВЦІВ =====\n";

    while (fin >> e.surname >> e.initials >> e.position >> e.hireYear >> e.salary) {
        printEmployee(e);
        cout << "---------------------------\n";
    }

    fin.close();
    waitForEnter();
}

bool findEmployee(const string &filename, const string &surname, Employee &result) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Помилка відкриття файлу!\n";
        return false;
    }

    Employee e;

    while (fin >> e.surname >> e.initials >> e.position >> e.hireYear >> e.salary) {
        if (e.surname == surname) {
            result = e;
            fin.close();
            return true;
        }
    }

    fin.close();
    return false;
}

void printEmployee(const Employee &e) {
    cout << "Прізвище: " << e.surname << endl;
    cout << "Ініціали: " << e.initials << endl;
    cout << "Посада: " << e.position << endl;
    cout << "Рік прийому: " << e.hireYear << endl;
    cout << "Оклад: " << e.salary << endl;
}

void waitForEnter() {
    cout << "Натисніть Enter для продовження...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}