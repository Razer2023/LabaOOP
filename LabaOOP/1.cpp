#include <iostream>
#include <cstdint> // Добавляем для uintptr_t

int main() {
    int n;

    std::cout << "Введите размер массива: ";
    std::cin >> n;

    if (n <= 0) {
        std::cout << "Размер массива должен быть положительным числом!" << std::endl;
        return 1;
    }

    int* arr = new int[n];

    std::cout << "Введите " << n << " целых чисел:" << std::endl;
    for (int i = 0; i < n; i++) {
        std::cin >> arr[i];
    }

    std::cout << "\nАдрес начала массива: " << arr << std::endl;
    std::cout << "Адрес начала массива (в шестнадцатеричном формате): "
        << std::hex << reinterpret_cast<uintptr_t>(arr) << std::dec << std::endl;

    std::cout << "\nСодержимое массива и расстояния от начала:" << std::endl;
    for (int i = 0; i < n; i++) {
        std::cout << "arr[" << i << "] = " << arr[i]
            << ", адрес: " << &arr[i]
            << ", расстояние от начала: " << (&arr[i] - arr)
            << " элементов (" << (&arr[i] - arr) * sizeof(int) << " байт)"
            << std::endl;
    }

    delete[] arr;

    return 0;
}
