#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "TForwardList.h"

// Задача 7: перевернуть k узлов, начиная с позиции pos (нумерация с 1), за один проход.
template <typename T>
void reverseBlock(TForwardList<T>& list, size_t pos, size_t k) {
    if (pos == 0) throw std::out_of_range("позиция должна начинаться с 1");
    if (k < 2) return;                      // блок из 0 или 1 узла не меняем

    list.push_front(T());                   // временный узел перед головой
    try {
        // prev — узел перед блоком
        auto prev = list.begin();
        for (size_t i = 1; i < pos; i++) {
            if (prev == list.end()) throw std::out_of_range("блок начинается за концом списка");
            ++prev;
        }
        if (prev == list.end()) throw std::out_of_range("блок начинается за концом списка");

        // first — первый узел блока
        auto first = prev;
        ++first;

        // переносим каждый следующий узел сразу после prev
        for (size_t i = 1; i < k; i++) {
            auto next = first;
            if (next == list.end()) throw std::out_of_range("блок выходит за конец списка");
            ++next;
            if (next == list.end()) throw std::out_of_range("блок выходит за конец списка");
            T value = *next;
            list.erase_after(first);
            list.insert_after(prev, value);
        }
    } catch (...) {
        list.pop_front();
        throw;
    }
    list.pop_front();                       // убираем временный узел
}

#ifndef DS_NO_MAIN
// Ввод: элементы списка через пробел, затем позиция начала блока и его длина.
// Пример:
//   1 2 3 4 5 6 7
//   2 4
// результат: 1 5 4 3 2 6 7
int main() {
    std::cout << "Введите элементы списка через пробел:\n";
    std::string line;
    std::getline(std::cin, line);

    std::vector<int> values;
    std::istringstream in(line);
    int x;
    while (in >> x) {
        values.push_back(x);
    }

    if (values.empty()) {
        std::cout << "Список пуст, переворачивать нечего\n";
        return 0;
    }

    TForwardList<int> list;
    for (auto it = values.rbegin(); it != values.rend(); ++it) {
        list.push_front(*it);
    }

    std::cout << "Введите позицию начала блока и его длину:\n";
    size_t pos, k;
    if (!(std::cin >> pos >> k)) {
        std::cout << "Нужно ввести два целых числа\n";
        return 1;
    }

    try {
        reverseBlock(list, pos, k);
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
        return 1;
    }

    std::cout << "Результат: " << list << "\n";
    return 0;
}
#endif
