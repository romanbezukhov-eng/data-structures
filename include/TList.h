#ifndef DATA_STRUCTURES_TLIST_H
#define DATA_STRUCTURES_TLIST_H

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

template <typename T>
struct TListNode {
    T data;
    TListNode* prev;
    TListNode* next;

    TListNode(const T& value, TListNode* prevNode = nullptr, TListNode* nextNode = nullptr)
        : data(value), prev(prevNode), next(nextNode) {}
};

template <typename T>
class TList {
private:
    using Node = TListNode<T>;

    Node* first = nullptr;
    Node* last = nullptr;
    size_t count = 0;

public:
    class iterator {
        friend class TList;
        Node* cur;

    public:
        iterator(Node* node) : cur(node) {}

        T& operator*() const { return cur->data; }
        T* operator->() const { return &cur->data; }

        iterator& operator++() {
            cur = cur->next;
            return *this;
        }

        iterator operator++(int) {
            iterator old = *this;
            cur = cur->next;
            return old;
        }

        // --end() не поддерживаем: у end() нет узла, поэтому назад идти неоткуда
        iterator& operator--() {
            cur = cur->prev;
            return *this;
        }

        iterator operator--(int) {
            iterator old = *this;
            cur = cur->prev;
            return old;
        }

        bool operator==(const iterator& other) const { return cur == other.cur; }
        bool operator!=(const iterator& other) const { return cur != other.cur; }
    };

    class const_iterator {
        friend class TList;
        Node* cur;

    public:
        const_iterator(Node* node) : cur(node) {}

        const T& operator*() const { return cur->data; }
        const T* operator->() const { return &cur->data; }

        const_iterator& operator++() {
            cur = cur->next;
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator old = *this;
            cur = cur->next;
            return old;
        }

        const_iterator& operator--() {
            cur = cur->prev;
            return *this;
        }

        const_iterator operator--(int) {
            const_iterator old = *this;
            cur = cur->prev;
            return old;
        }

        bool operator==(const const_iterator& other) const { return cur == other.cur; }
        bool operator!=(const const_iterator& other) const { return cur != other.cur; }
    };

    TList() = default;

    explicit TList(size_t n, const T& value = T()) {
        for (size_t i = 0; i < n; i++) {
            push_back(value);
        }
    }

    TList(const TList& other) {
        for (Node* cur = other.first; cur != nullptr; cur = cur->next) {
            push_back(cur->data);
        }
    }

    TList& operator=(const TList& other) {
        if (this != &other) {
            TList tmp(other);  // сначала копия, потом обмен
            std::swap(first, tmp.first);
            std::swap(last, tmp.last);
            std::swap(count, tmp.count);
        }
        return *this;
    }

    ~TList() {
        clear();
    }

    bool empty() const { return count == 0; }
    size_t size() const { return count; }

    T& front() {
        if (first == nullptr) throw std::out_of_range("TList is empty");
        return first->data;
    }

    const T& front() const {
        if (first == nullptr) throw std::out_of_range("TList is empty");
        return first->data;
    }

    T& back() {
        if (last == nullptr) throw std::out_of_range("TList is empty");
        return last->data;
    }

    const T& back() const {
        if (last == nullptr) throw std::out_of_range("TList is empty");
        return last->data;
    }

    // вставка перед позицией pos: O(1)
    // pos == end() означает вставку в конец
    iterator insert(iterator pos, const T& value) {
        Node* nextNode = pos.cur;
        Node* prevNode = (nextNode != nullptr) ? nextNode->prev : last;

        Node* node = new Node(value, prevNode, nextNode);

        if (prevNode != nullptr) {
            prevNode->next = node;
        } else {
            first = node;
        }

        if (nextNode != nullptr) {
            nextNode->prev = node;
        } else {
            last = node;
        }

        count++;
        return iterator(node);
    }

    // удаление элемента в позиции pos: O(1)
    // возвращает итератор на следующий элемент
    iterator erase(iterator pos) {
        if (pos.cur == nullptr) throw std::out_of_range("erase: invalid position");

        Node* victim = pos.cur;
        Node* prevNode = victim->prev;
        Node* nextNode = victim->next;

        if (prevNode != nullptr) {
            prevNode->next = nextNode;
        } else {
            first = nextNode;
        }

        if (nextNode != nullptr) {
            nextNode->prev = prevNode;
        } else {
            last = prevNode;
        }

        delete victim;
        count--;
        return iterator(nextNode);
    }

    void push_front(const T& value) {
        insert(iterator(first), value);
    }

    void push_back(const T& value) {
        insert(end(), value);
    }

    void pop_front() {
        if (first == nullptr) throw std::out_of_range("TList is empty");
        erase(iterator(first));
    }

    void pop_back() {
        if (last == nullptr) throw std::out_of_range("TList is empty");
        erase(iterator(last));
    }

    void clear() {
        while (first != nullptr) {
            pop_front();
        }
    }

    iterator begin() { return iterator(first); }
    iterator end() { return iterator(nullptr); }
    const_iterator begin() const { return const_iterator(first); }
    const_iterator end() const { return const_iterator(nullptr); }

    friend std::ostream& operator<<(std::ostream& out, const TList& list) {
        for (const T& value : list) {
            out << value << " ";
        }
        return out;
    }
};

#endif //DATA_STRUCTURES_TLIST_H