#include <iostream>
#include <vector>
#include <string>
#include <memory>

//класс Component
class Component {
protected:
    std::string name;
    double weight;
    Component(const std::string& n, double w) : name(n), weight(w) {
        std::cout << "Создан компонент: " << name << " (вес: " << weight << ")\n";
    }
public:
    virtual ~Component() {
        std::cout << "Удален компонент: " << name << "\n";
    }
    virtual void display() const = 0;
    virtual double getTotalWeight() const = 0;
    virtual std::string getType() const = 0;
    const std::string& getName() const { return name; }
    double getWeight() const { return weight; }
};
//класс Деталь
class Detail : public Component {
protected:
    std::string material;

    Detail(const std::string& n, double w, const std::string& m)
        : Component(n, w), material(m) {
    }
public:
    ~Detail() override {
        std::cout << "Удалена деталь: " << name << "\n";
    }
    void display() const override {
        std::cout << "Деталь: " << name << ", материал: " << material
            << ", вес: " << weight << " кг\n";
    }
    double getTotalWeight() const override {
        return weight;
    }
    std::string getType() const override {
        return "Деталь";
    }
    const std::string& getMaterial() const { return material; }
    // Статический метод для создания объектов
    static std::unique_ptr<Detail> create(const std::string& n, double w, const std::string& m) {
        return std::unique_ptr<Detail>(new Detail(n, w, m));
    }
};
//класс Сборка
class Assembly : public Component {
protected:
    std::vector<std::unique_ptr<Component>> components;
    Assembly(const std::string& n, double w) : Component(n, w) {}
public:
    ~Assembly() override {
        std::cout << "Удалена сборка: " << name << "\n";
    }
    void addComponent(std::unique_ptr<Component> component) {
        components.push_back(std::move(component));
    }
    void display() const override {
        std::cout << "Сборка: " << name << ", общий вес: " << getTotalWeight()
            << " кг, содержит " << components.size() << " компонентов:\n";

        for (const auto& comp : components) {
            std::cout << "  - ";
            comp->display();
        }
    }
    double getTotalWeight() const override {
        double total = weight;
        for (const auto& comp : components) {
            total += comp->getTotalWeight();
        }
        return total;
    }
    std::string getType() const override {
        return "Сборка";
    }
    size_t getComponentCount() const {
        return components.size();
    }
    //создание объектов
    static std::unique_ptr<Assembly> create(const std::string& n, double w) {
        return std::unique_ptr<Assembly>(new Assembly(n, w));
    }
};
template<typename T, typename... Args>
std::unique_ptr<T> createComponent(Args&&... args) {
    if constexpr (std::is_same_v<T, Detail>) {
        return Detail::create(std::forward<Args>(args)...);
    }
    else if constexpr (std::is_same_v<T, Assembly>) {
        return Assembly::create(std::forward<Args>(args)...);
    }
}
//работа с хранилищем
void demonstrateStorage(const std::vector<std::unique_ptr<Component>>& storage) {
    std::cout << "\nХРАНИЛИЩЕ\n";
    std::cout << "Всего компонентов: " << storage.size() << "\n\n";

    for (size_t i = 0; i < storage.size(); ++i) {
        std::cout << "Компонент #" << (i + 1) << ":\n";
        storage[i]->display();
        std::cout << "Тип: " << storage[i]->getType() << "\n";
        std::cout << "Общий вес: " << storage[i]->getTotalWeight() << " кг\n";
        std::cout << "-------------------------\n";
    }
}
int main() {
    std::vector<std::unique_ptr<Component>> storage;
    std::cout << "СОЗДАНИЕ КОМПОНЕНТОВ\n";
    auto bolt = Detail::create("Болт M10", 0.1, "Сталь");
    auto nut = Detail::create("Гайка M10", 0.05, "Сталь");
    auto washer = Detail::create("Шайба 10мм", 0.02, "Сталь");
    auto bearing = Detail::create("Подшипник 6305", 0.8, "Сталь/Латунь");
    auto housing = Detail::create("Корпус", 2.5, "Алюминий");
    auto fasteningKit = Assembly::create("Комплект крепежа", 0.1);
    auto mechanism = Assembly::create("Механизм привода", 1.2);

    auto sensor = createComponent<Detail>("Датчик температуры", 0.3, "Пластик/Медь");
    fasteningKit->addComponent(std::move(bolt));
    fasteningKit->addComponent(std::move(nut));
    fasteningKit->addComponent(std::move(washer));
    mechanism->addComponent(std::move(bearing));
    mechanism->addComponent(std::move(housing));
    auto mainAssembly = Assembly::create("Главный узел", 3.0);
    mainAssembly->addComponent(std::move(fasteningKit));
    mainAssembly->addComponent(std::move(mechanism));
    storage.push_back(std::move(mainAssembly));
    storage.push_back(std::move(sensor));
    storage.push_back(Detail::create("Крышка", 0.7, "Пластик"));
    demonstrateStorage(storage);
    std::cout << "\nСТАТИСТИКА\n";
    double totalWeight = 0;
    int detailCount = 0;
    int assemblyCount = 0;

    for (const auto& comp : storage) {
        totalWeight += comp->getTotalWeight();
        if (comp->getType() == "Деталь") {
            detailCount++;
        }
        else {
            assemblyCount++;
        }
    }
    std::cout << "Всего деталей: " << detailCount << "\n";
    std::cout << "Всего сборок: " << assemblyCount << "\n";
    std::cout << "Общий вес всех компонентов: " << totalWeight << " кг\n";

    return 0;
}
