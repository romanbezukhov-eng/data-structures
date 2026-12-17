#ifndef DATA_STRUCTURES_TFORWARDLIST_H
#define DATA_STRUCTURES_TFORWARDLIST_H

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

template <typename T>
struct TForwardListNode {
    T data;
    TForwardListNode* next;

    TForwardListNode(const T& value, TForwardListNode* nextNode = nullptr)
        : data(value), next(nextNode) {}
};

template <typename T>
class TForwardList {
private:
    using Node = TForwardListNode<T>;

    Node* first = nullptr;

public:
    class iterator {
        friend class TForwardList;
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

        bool operator==(const iterator& other) const { return cur == other.cur; }
        bool operator!=(const iterator& other) const { return cur != other.cur; }
    };

    class const_iterator {
        friend class TForwardList;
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

        bool operator==(const const_iterator& other) const { return cur == other.cur; }
        bool operator!=(const const_iterator& other) const { return cur != other.cur; }
    };

    TForwardList() = default;

    explicit TForwardList(size_t n, const T& value = T()) {
        for (size_t i = 0; i < n; i++) {
            push_front(value);
        }
    }

    TForwardList(const TForwardList& other) {
        Node* tail = nullptr;
        for (Node* cur = other.first; cur != nullptr; cur = cur->next) {
            Node* node = new Node(cur->data);
            if (tail == nullptr) {
                first = node;
            } else {
                tail->next = node;
            }
            tail = node;
        }
    }

    TForwardList& operator=(const TForwardList& other) {
        if (this != &other) {
            TForwardList tmp(other);  // сначала копия, потом обмен
            std::swap(first, tmp.first);
        }
        return *this;
    }

    ~TForwardList() {
        clear();
    }

    bool empty() const { return first == nullptr; }

    // O(n): список не хранит свой размер
    size_t size() const {
        size_t count = 0;
        for (Node* cur = first; cur != nullptr; cur = cur->next) {
            count++;
        }
        return count;
    }

    T& front() {
        if (first == nullptr) throw std::out_of_range("TForwardList is empty");
        return first->data;
    }

    const T& front() const {
        if (first == nullptr) throw std::out_of_range("TForwardList is empty");
        return first->data;
    }

    void push_front(const T& value) {
        first = new Node(value, first);
    }

    void pop_front() {
        if (first == nullptr) throw std::out_of_range("TForwardList is empty");
        Node* tmp = first;
        first = first->next;
        delete tmp;
    }

    void clear() {
        while (first != nullptr) {
            pop_front();
        }
    }

    // вставка после позиции pos: O(1)
    iterator insert_after(iterator pos, const T& value) {
        if (pos.cur == nullptr) throw std::out_of_range("insert_after: invalid position");
        Node* node = new Node(value, pos.cur->next);
        pos.cur->next = node;
        return iterator(node);
    }

    // удаление элемента, стоящего после pos: O(1)
    // возвращает итератор на элемент, который стал после pos
    iterator erase_after(iterator pos) {
        if (pos.cur == nullptr || pos.cur->next == nullptr) {
            throw std::out_of_range("erase_after: nothing to erase");
        }
        Node* victim = pos.cur->next;
        pos.cur->next = victim->next;
        delete victim;
        return iterator(pos.cur->next);
    }

    iterator begin() { return iterator(first); }
    iterator end() { return iterator(nullptr); }
    const_iterator begin() const { return const_iterator(first); }
    const_iterator end() const { return const_iterator(nullptr); }

    friend std::ostream& operator<<(std::ostream& out, const TForwardList& list) {
        for (const T& value : list) {
            out << value << " ";
        }
        return out;
    }
};

#endif //DATA_STRUCTURES_TFORWARDLIST_H