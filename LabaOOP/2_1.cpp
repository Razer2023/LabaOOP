#include <iostream>
#include <string>
using namespace std;

class Publication {
protected:
    string title;
    float price;

public:
    Publication() : title(""), price(0.0) {}

    virtual void getdata() {
        cout << "Введите название: ";
        cin.ignore();
        getline(cin, title);
        cout << "Введите цену: ";
        cin >> price;
    }

    virtual void putdata() const {
        cout << "Название: " << title << endl;
        cout << "Цена: " << price << " руб." << endl;
    }

    virtual ~Publication() {}
};

class Book : public Publication {
private:
    int pages;

public:
    Book() : pages(0) {}

    void getdata() override {
        Publication::getdata();
        cout << "Введите количество страниц: ";
        cin >> pages;
    }

    void putdata() const override {
        Publication::putdata();
        cout << "Количество страниц: " << pages << endl;
        cout << "-----------------------------------" << endl;
    }
};

class Tape : public Publication {
private:
    float minutes;

public:
    Tape() : minutes(0.0) {}

    void getdata() override {
        Publication::getdata();
        cout << "Введите время записи (в минутах): ";
        cin >> minutes;
    }

    void putdata() const override {
        Publication::putdata();
        cout << "Время записи: " << minutes << " минут" << endl;
        cout << "----------------------------------" << endl;
    }
};

int main() {
    Publication* publications[2];

    publications[0] = new Book();
    cout << "Ввод данных о книге: " << endl;
    publications[0]->getdata();

    publications[1] = new Tape();
    cout << "\nВвод данных об аудиозаписи: " << endl;
    publications[1]->getdata();

    cout << "\nИнформация о публикациях: " << endl;
    for (int i = 0; i < 2; i++) {
        publications[i]->putdata();
    }

    for (int i = 0; i < 2; i++) {
        delete publications[i];
    }

    return 0;
}