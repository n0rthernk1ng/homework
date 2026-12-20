#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Record {
    string surname;
    string birthDate;
    string phone;
};

void printAll(vector<Record>& book) {
    if (book.size() == 0) {
        cout << "Записей нет" << endl;
        return;
    }
    for (int i = 0; i < book.size(); i++) {
        cout << i + 1 << ") " << book[i].surname << " "
             << book[i].birthDate << " " << book[i].phone << endl;
    }
}

void addRecord(vector<Record>& book) {
    Record r;
    cout << "Введите фамилию: ";
    cin >> r.surname;
    cout << "Введите дату рождения (дд.мм.гггг): ";
    cin >> r.birthDate;
    cout << "Введите номер телефона: ";
    cin >> r.phone;
    book.push_back(r);
    cout << "Запись добавлена" << endl;
}

void deleteRecord(vector<Record>& book) {
    if (book.size() == 0) {
        cout << "Записей нет" << endl;
        return;
    }
    int num;
    cout << "Введите номер записи: ";
    cin >> num;
    if (num < 1 || num > book.size()) {
        cout << "Неверный номер" << endl;
        return;
    }
    book.erase(book.begin() + num - 1);
    cout << "Запись удалена" << endl;
}

void findBySurname(vector<Record>& book) {
    string s;
    int found = 0;
    cout << "Введите фамилию: ";
    cin >> s;
    for (int i = 0; i < book.size(); i++)
        if (book[i].surname == s) {
            cout << book[i].surname << " " << book[i].birthDate << " " << book[i].phone << endl;
            found = 1;
        }
    if (found == 0)
        cout << "Запись не найдена" << endl;
}

void findByBirthDate(vector<Record>& book) {
    string s;
    int found = 0;
    cout << "Введите дату рождения (дд.мм.гггг): ";
    cin >> s;
    for (int i = 0; i < book.size(); i++)
        if (book[i].birthDate == s) {
            cout << book[i].surname << " " << book[i].birthDate << " " << book[i].phone << endl;
            found = 1;
        }
    if (found == 0)
        cout << "Запись не найдена" << endl;
}

void findByPhone(vector<Record>& book) {
    string s;
    int found = 0;
    cout << "Введите номер телефона: ";
    cin >> s;
    for (int i = 0; i < book.size(); i++)
        if (book[i].phone == s) {
            cout << book[i].surname << " " << book[i].birthDate << " " << book[i].phone << endl;
            found = 1;
        }
    if (found == 0)
        cout << "Запись не найдена" << endl;
}

bool compareSurname(Record a, Record b) {
    return a.surname < b.surname;
}

bool compareBirthDate(Record a, Record b) {
    return a.birthDate < b.birthDate;
}

bool comparePhone(Record a, Record b) {
    return a.phone < b.phone;
}

int main() {
    setlocale(LC_ALL, "Russian");

    vector<Record> book;
    int choice = 1;

    while (choice != 0) {
        cout << endl;
        cout << "1 - добавить запись" << endl;
        cout << "2 - удалить запись" << endl;
        cout << "3 - найти по фамилии" << endl;
        cout << "4 - найти по дате рождения" << endl;
        cout << "5 - найти по номеру телефона" << endl;
        cout << "6 - сортировать по фамилии" << endl;
        cout << "7 - сортировать по дате рождения" << endl;
        cout << "8 - сортировать по номеру телефона" << endl;
        cout << "9 - вывести все записи" << endl;
        cout << "0 - выход" << endl;
        cout << "Введите номер команды: ";
        cin >> choice;

        if (choice == 1)
            addRecord(book);
        if (choice == 2)
            deleteRecord(book);
        if (choice == 3)
            findBySurname(book);
        if (choice == 4)
            findByBirthDate(book);
        if (choice == 5)
            findByPhone(book);
        if (choice == 6)
            sort(book.begin(), book.end(), compareSurname);
        if (choice == 7)
            sort(book.begin(), book.end(), compareBirthDate);
        if (choice == 8)
            sort(book.begin(), book.end(), comparePhone);
        if (choice == 9)
            printAll(book);
    }

    return 0;
}
