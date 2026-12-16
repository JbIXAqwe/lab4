#ifndef TDOUBLY_LIST_H
#define TDOUBLY_LIST_H

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

template<typename T>
class TDoublyList {
    struct TNode {
        T value;
        TNode* pNext;
        TNode* pPrev;
    };

    TNode* pFirst = nullptr;
    TNode* pLast = nullptr;
    std::size_t sz = 0;

    void RemoveNode(TNode* node) {
        // Крайние узлы меняют начало или конец списка.
        if (node->pPrev) {
            node->pPrev->pNext = node->pNext;
        } else {
            pFirst = node->pNext;
        }

        if (node->pNext) {
            node->pNext->pPrev = node->pPrev;
        } else {
            pLast = node->pPrev;
        }

        delete node;
        --sz;
    }

public:
    TDoublyList() = default;

    // Делегирующий конструктор позволяет деструктору очистить частичную копию.
    TDoublyList(const std::vector<T>& values) : TDoublyList() {
        for (const T& value : values) {
            PushBack(value);
        }
    }

    TDoublyList(const TDoublyList& other) : TDoublyList() {
        for (const TNode* node = other.pFirst; node; node = node->pNext) {
            PushBack(node->value);
        }
    }

    TDoublyList(TDoublyList&& other) noexcept {
        Swap(other);
    }

    TDoublyList& operator=(const TDoublyList& other) {
        if (this != &other) {
            TDoublyList copy(other);
            Swap(copy);
        }
        return *this;
    }

    TDoublyList& operator=(TDoublyList&& other) noexcept {
        if (this != &other) {
            Clear();
            Swap(other);
        }
        return *this;
    }

    ~TDoublyList() {
        Clear();
    }

    void Clear() {
        while (pFirst) {
            TNode* node = pFirst;
            pFirst = node->pNext;
            delete node;
        }
        pLast = nullptr;
        sz = 0;
    }

    void Swap(TDoublyList& other) noexcept {
        std::swap(pFirst, other.pFirst);
        std::swap(pLast, other.pLast);
        std::swap(sz, other.sz);
    }

    void PushFront(const T& value) {
        TNode* node = new TNode{value, pFirst, nullptr};
        if (pFirst) {
            pFirst->pPrev = node;
        } else {
            pLast = node;
        }
        pFirst = node;
        ++sz;
    }

    void PushBack(const T& value) {
        TNode* node = new TNode{value, nullptr, pLast};
        if (pLast) {
            pLast->pNext = node;
        } else {
            pFirst = node;
        }
        pLast = node;
        ++sz;
    }

    void PopFront() {
        if (IsEmpty()) {
            throw std::out_of_range("List is empty");
        }
        RemoveNode(pFirst);
    }

    void PopBack() {
        if (IsEmpty()) {
            throw std::out_of_range("List is empty");
        }
        RemoveNode(pLast);
    }

    bool Remove(const T& value) {
        TNode* node = pFirst;
        while (node && node->value != value) {
            node = node->pNext;
        }
        if (!node) {
            return false;
        }
        RemoveNode(node);
        return true;
    }

    void Erase(std::size_t index) {
        if (index >= sz) {
            throw std::out_of_range("Index out of range");
        }

        // До нужного узла идём от ближайшего края.
        TNode* node;
        if (index < sz / 2) {
            node = pFirst;
            for (std::size_t i = 0; i < index; ++i) {
                node = node->pNext;
            }
        } else {
            node = pLast;
            for (std::size_t i = sz - 1; i > index; --i) {
                node = node->pPrev;
            }
        }
        RemoveNode(node);
    }

    T& Front() {
        if (IsEmpty()) {
            throw std::out_of_range("List is empty");
        }
        return pFirst->value;
    }

    T& Back() {
        if (IsEmpty()) {
            throw std::out_of_range("List is empty");
        }
        return pLast->value;
    }

    bool IsEmpty() const {
        return sz == 0;
    }

    std::size_t Size() const {
        return sz;
    }

    void Print() const {
        for (const TNode* node = pFirst; node; node = node->pNext) {
            std::cout << node->value << " <-> ";
        }
        std::cout << "nullptr\n";
    }
};

#endif
