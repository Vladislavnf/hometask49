#include <iostream>
#include <string>
using namespace std;


class Pet {
protected:
    string name;
    string characteristic;
public:
    Pet(const string& n, const string& c) : name(n), characteristic(c) {}

    virtual void ShowInfo() const {
        cout << "Ім'я: " << name << ", Характеристика: " << characteristic << endl;
    }

    virtual ~Pet() {}
};


class Dog : public Pet {
public:
    Dog(const string& n, const string& c) : Pet(n, c) {}
    void ShowInfo() const override {
        cout << "Собака -> ";
        Pet::ShowInfo();
    }
};

class Cat : public Pet {
public:
    Cat(const string& n, const string& c) : Pet(n, c) {}
    void ShowInfo() const override {
        cout << "Кішка -> ";
        Pet::ShowInfo();
    }
};

class Parrot : public Pet {
public:
    Parrot(const string& n, const string& c) : Pet(n, c) {}
    void ShowInfo() const override {
        cout << "Папуга -> ";
        Pet::ShowInfo();
    }
};


int main() {
    Dog d("Барсик", "Вірний та грайливий");
    Cat c("Мурка", "Лагідна та незалежна");
    Parrot p("Кеша", "Любить говорити");

    d.ShowInfo();
    c.ShowInfo();
    p.ShowInfo();

    return 0;
}