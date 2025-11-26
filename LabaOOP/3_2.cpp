#include <iostream>
#include <vector>
#include <memory>
#include <random>
#include <ctime>
class Base {
protected:
    int id;
    Base(int id) : id(id) {
        std::cout << "Ñîçäàí Base #" << id << std::endl;
    }
public:
    virtual ~Base() {
        std::cout << "Óäàëåí Base #" << id << std::endl;
    }
    virtual void showType() const {
        std::cout << "Îáúåêò Base #" << id << std::endl;
    }
    virtual int calculate() const {
        return id * 10;
    }
    virtual std::unique_ptr<Base> clone() const = 0;
    int getId() const { return id; }
};
class Derived : public Base {
private:
    double value;
    Derived(int id, double val) : Base(id), value(val) {
        std::cout << "Ñîçäàí Derived #" << id << " ñî çíà÷åíèåì " << value << std::endl;
    }
public:
    ~Derived() override {
        std::cout << "Óäàëåí Derived #" << id << std::endl;
    }

    void showType() const override {
        std::cout << "Îáúåêò Derived #" << id << " (çíà÷åíèå: " << value << ")" << std::endl;
    }
    int calculate() const override {
        return static_cast<int>(id * value);
    }
    std::unique_ptr<Base> clone() const override {
        return std::unique_ptr<Base>(new Derived(id, value));
    }
    double getValue() const { return value; }
    static std::unique_ptr<Base> create(int id) {
        return std::unique_ptr<Base>(new Derived(id, id * 3.14));
    }
    static std::unique_ptr<Base> create(int id, double value) {
        return std::unique_ptr<Base>(new Derived(id, value));
    }
};
class BaseFactory {
public:
    static std::unique_ptr<Base> create(int id) {
        return std::unique_ptr<Base>(new class BaseImpl(id));
    }
private:
    class BaseImpl : public Base {
    public:
        BaseImpl(int id) : Base(id) {}
        std::unique_ptr<Base> clone() const override {
            return std::unique_ptr<Base>(new BaseImpl(id));
        }
    };
};
std::vector<std::unique_ptr<Base>> storage;
void add(std::unique_ptr<Base> obj) {
    if (obj) {
        std::cout << "Äîáàâëåíèå â õðàíèëèùå: ";
        obj->showType();
        storage.push_back(std::move(obj));
    }
}
int getRandomNumber(int min, int max) {
    static std::mt19937 generator(static_cast<unsigned>(std::time(nullptr)));
    std::uniform_int_distribution<int> distribution(min, max);
    return distribution(generator);
}
int main() {
    std::cout << "ÑÎÇÄÀÍÈÅ ÎÁÚÅÊÒÎÂ" << std::endl;
    const int NUM_OBJECTS = 6;
    for (int i = 0; i < NUM_OBJECTS; ++i) {
        int randomId = getRandomNumber(1, 100);
        int randomType = getRandomNumber(0, 1);

        std::unique_ptr<Base> newObject;
        if (randomType == 0) {
            std::cout << "[" << i + 1 << "] Ñîçäàíèå Base: ";
            newObject = BaseFactory::create(randomId * 2);
        }
        else {
            std::cout << "[" << i + 1 << "] Ñîçäàíèå Derived: ";
            newObject = Derived::create(randomId * 2 + 1, randomId * 2.5);
        }
        if (newObject) {
            auto copy = newObject->clone();
            add(std::move(copy));
        }
        std::cout << std::endl;
    }
    std::cout << "\nÄÅÌÎÍÑÒÐÀÖÈß ÏÎËÈÌÎÐÔÍÎÃÎ ÏÎÂÅÄÅÍÈß" << std::endl;

    for (size_t i = 0; i < storage.size(); ++i) {
        std::cout << "Îáúåêò #" << i + 1 << " èç õðàíèëèùà:" << std::endl;
        std::cout << "  - showType(): ";
        storage[i]->showType();
        std::cout << "  - calculate(): " << storage[i]->calculate() << std::endl;
        Derived* derivedPtr = dynamic_cast<Derived*>(storage[i].get());
        if (derivedPtr) {
            std::cout << "  - Ðåàëüíûé òèï: Derived, çíà÷åíèå: " << derivedPtr->getValue() << std::endl;
        }
        else {
            std::cout << "  - Ðåàëüíûé òèï: Base" << std::endl;
        }
        std::cout << std::endl;
    }
    std::cout << "ÑÒÀÒÈÑÒÈÊÀ" << std::endl;
    int baseCount = 0;
    int derivedCount = 0;
    int totalCalculation = 0;
    for (const auto& obj : storage) {
        if (dynamic_cast<Derived*>(obj.get())) {
            derivedCount++;
        }
        else {
            baseCount++;
        }
        totalCalculation += obj->calculate();
    }
    std::cout << "Âñåãî îáúåêòîâ â õðàíèëèùå: " << storage.size() << std::endl;
    std::cout << "Êîëè÷åñòâî Base: " << baseCount << std::endl;
    std::cout << "Êîëè÷åñòâî Derived: " << derivedCount << std::endl;
    std::cout << "Ñóììà âñåõ calculate(): " << totalCalculation << std::endl;

    std::cout << "\nÎÑÂÎÁÎÆÄÅÍÈÅ ÐÅÑÓÐÑÎÂ" << std::endl;
    //î÷èñòêà õðàíèëèùà
    storage.clear();
    std::cout << "Âñå ðåñóðñû îñâîáîæäåíû!" << std::endl;
    return 0;
}
