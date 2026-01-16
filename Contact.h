#pragma once
#include <iostream>
#include <cstring>

class Contact {
    char* name;              
    char homePhone[20];
    char workPhone[20];
    char mobilePhone[20];
    char extraInfo[100];

public:
    Contact() : name(nullptr) {
        homePhone[0] = workPhone[0] = mobilePhone[0] = extraInfo[0] = '\0';
    }

    Contact(const char* n, const char* home, const char* work,
        const char* mobile, const char* extra)
    {
        name = new char[strlen(n) + 1];
        strcpy(name, n);

        strcpy(homePhone, home);
        strcpy(workPhone, work);
        strcpy(mobilePhone, mobile);
        strcpy(extraInfo, extra);
    }

    Contact(const Contact& other)
    {
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);

        strcpy(homePhone, other.homePhone);
        strcpy(workPhone, other.workPhone);
        strcpy(mobilePhone, other.mobilePhone);
        strcpy(extraInfo, other.extraInfo);
    }

    ~Contact() {
        delete[] name;
    }

    Contact& operator=(const Contact& other)
    {
        if (this == &other) return *this;

        delete[] name;
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);

        strcpy(homePhone, other.homePhone);
        strcpy(workPhone, other.workPhone);
        strcpy(mobilePhone, other.mobilePhone);
        strcpy(extraInfo, other.extraInfo);

        return *this;
    }

    inline const char* getName() const { return name; }

    void print() const {
        std::cout << "ПІБ: " << name << "\n"
            << "Домашній: " << homePhone << "\n"
            << "Робочий: " << workPhone << "\n"
            << "Мобільний: " << mobilePhone << "\n"
            << "Додаткова інформація: " << extraInfo << "\n";
    }

    void saveToFile(std::ofstream& out) const {
        size_t len = strlen(name) + 1;
        out.write((char*)&len, sizeof(len));
        out.write(name, len);

        out.write(homePhone, sizeof(homePhone));
        out.write(workPhone, sizeof(workPhone));
        out.write(mobilePhone, sizeof(mobilePhone));
        out.write(extraInfo, sizeof(extraInfo));
    }

    void loadFromFile(std::ifstream& in) {
        size_t len;
        in.read((char*)&len, sizeof(len));

        delete[] name;
        name = new char[len];
        in.read(name, len);

        in.read(homePhone, sizeof(homePhone));
        in.read(workPhone, sizeof(workPhone));
        in.read(mobilePhone, sizeof(mobilePhone));
        in.read(extraInfo, sizeof(extraInfo));
    }
};
