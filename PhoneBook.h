#pragma once
#include "Contact.h"
#include <fstream>

class PhoneBook {
    Contact* contacts;
    int size;

public:
    PhoneBook() : contacts(nullptr), size(0) {}

    ~PhoneBook() { delete[] contacts; }

    
    void addContact(const Contact& c) {
        Contact* newArr = new Contact[size + 1];

        for (int i = 0; i < size; i++)
            newArr[i] = contacts[i];

        newArr[size] = c;

        delete[] contacts;
        contacts = newArr;
        size++;
    }

   
    void deleteContact(const char* name) {
        int index = findIndex(name);
        if (index == -1) {
            std::cout << "Контакт не знайдено!\n";
            return;
        }

        Contact* newArr = new Contact[size - 1];
        for (int i = 0, j = 0; i < size; i++) {
            if (i != index) newArr[j++] = contacts[i];
        }

        delete[] contacts;
        contacts = newArr;
        size--;

        std::cout << "Контакт видалено!\n";
    }

    
    void search(const char* name) const {
        for (int i = 0; i < size; i++) {
            if (strcmp(contacts[i].getName(), name) == 0) {
                contacts[i].print();
                return;
            }
        }
        std::cout << "Контакт не знайдено!\n";
    }

    void showAll() const {
        if (size == 0) {
            std::cout << "Телефонна книга порожня!\n";
            return;
        }
        for (int i = 0; i < size; i++) {
            std::cout << "\n=== Контакт " << (i + 1) << " ===\n";
            contacts[i].print();
        }
    }

    
    void save(const char* filename) const {
        std::ofstream out(filename, std::ios::binary);
        out.write((char*)&size, sizeof(size));
        for (int i = 0; i < size; i++) contacts[i].saveToFile(out);
        out.close();
        std::cout << "Збережено у файл!\n";
    }

   
    void load(const char* filename) {
        std::ifstream in(filename, std::ios::binary);
        if (!in) {
            std::cout << "Файл не знайдено!\n";
            return;
        }

        delete[] contacts;

        in.read((char*)&size, sizeof(size));
        contacts = new Contact[size];

        for (int i = 0; i < size; i++) contacts[i].loadFromFile(in);

        in.close();
        std::cout << "Дані завантажено!\n";
    }

private:
    int findIndex(const char* name) const {
        for (int i = 0; i < size; i++)
            if (strcmp(contacts[i].getName(), name) == 0)
                return i;
        return -1;
    }
};
