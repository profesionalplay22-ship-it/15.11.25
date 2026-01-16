#include <iostream>
#include "PhoneBook.h"

void input(char* buf, int size) {
    std::cin.getline(buf, size);
}

int main() {
    PhoneBook book;

    while (true) {
        std::cout << "\n1. Додати контакт\n"
            "2. Видалити контакт\n"
            "3. Знайти контакт\n"
            "4. Показати всі контакти\n"
            "5. Зберегти у файл\n"
            "6. Завантажити з файлу\n"
            "0. Вихід\n"
            "Ваш вибір: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 0) break;

        char name[100], home[20], work[20], mobile[20], extra[100];

        switch (choice) {
        case 1:
            std::cout << "ПІБ: "; input(name, 100);
            std::cout << "Домашній: "; input(home, 20);
            std::cout << "Робочий: "; input(work, 20);
            std::cout << "Мобільний: "; input(mobile, 20);
            std::cout << "Додаткова інформація: "; input(extra, 100);

            book.addContact(Contact(name, home, work, mobile, extra));
            break;

        case 2:
            std::cout << "Введіть ПІБ: "; input(name, 100);
            book.deleteContact(name);
            break;

        case 3:
            std::cout << "Введіть ПІБ: "; input(name, 100);
            book.search(name);
            break;

        case 4:
            book.showAll();
            break;

        case 5:
            book.save("phonebook.dat");
            break;

        case 6:
            book.load("phonebook.dat");
            break;
        }
    }

    return 0;
}
