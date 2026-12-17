# data-structures

Учебная библиотека шаблонных структур данных на C++17. Заголовочные файлы находятся в `include/`, примеры задач — в `tasks/`, тесты Google Test — в `tests/`.

## Структуры данных

| Класс | Как работает | Основные операции |
|---|---|---|
| `TVector<T>` | Динамический массив с доступом по индексу за O(1). Метод `at()` проверяет границы. | `operator[]`, `at`, `push_back`, `pop_back`, `insert`, `erase` |
| `TStack<T>` | Стек (LIFO). Первым извлекается последний добавленный элемент. | `push`, `pop`, `top` |
| `TMinStack<T>` | Стек с дополнительным стеком минимумов. Метод `min()` возвращает минимум за O(1). | `push`, `pop`, `top`, `min` |
| `TQueue<T>` | Очередь (FIFO) на кольцевом буфере. Первым извлекается самый ранний из оставшихся элементов. | `push`, `pop`, `front`, `back` |
| `TForwardList<T>` | Односвязный список с обходом вперёд. Вставка и удаление выполняются после указанной позиции. | `push_front`, `pop_front`, `insert_after`, `erase_after` |
| `TList<T>` | Двусвязный список с обходом в обе стороны. Вставка выполняется перед указанной позицией, удаление — на самой позиции. | `push_front`, `push_back`, `pop_front`, `pop_back`, `insert`, `erase` |

Все классы поддерживают `empty()`, `size()` и `clear()`. У `TForwardList` вызов `size()` требует обхода всех узлов за O(n). У `TList` размер хранится в счётчике и доступен за O(1).

## Сборка и запуск тестов

Выполните из корня проекта. При первой сборке CMake скачает Google Test.

```sh
cmake -S . -B build
cmake --build build
(cd build && ctest --output-on-failure)
```

Чтобы запустить тесты обоих списков, включите `test_forward_list.cpp` и `test_list.cpp` в цель `ds_tests` в `tests/CMakeLists.txt` перед сборкой.

## Подключение к другому проекту

Добавьте в `CMakeLists.txt`, заменив `my_lab` на имя своей цели.

```cmake
include(FetchContent)
FetchContent_Declare(
    ds
    GIT_REPOSITORY https://github.com/romanbezukhov-eng/data-structures.git
    GIT_TAG main
)
FetchContent_MakeAvailable(ds)
target_link_libraries(my_lab PRIVATE ds)
```
