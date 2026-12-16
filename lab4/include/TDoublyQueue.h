#ifndef TDOUBLY_QUEUE_H
#define TDOUBLY_QUEUE_H

#include <cstddef>

#include "TDoublyList.h"

template<typename T>
class TDoublyQueue {
public:
    void PushBack(const T& value) {
        list.PushBack(value);
    }

    void PushFront(const T& value) {
        list.PushFront(value);
    }

    T PopFront() {
        // Сохраняем значение, пока узел ещё существует.
        T value = list.Front();
        list.PopFront();
        return value;
    }

    T PopBack() {
        T value = list.Back();
        list.PopBack();
        return value;
    }

    T& Front() {
        return list.Front();
    }

    T& Back() {
        return list.Back();
    }

    bool IsEmpty() const {
        return list.IsEmpty();
    }

    std::size_t Size() const {
        return list.Size();
    }

    void Clear() {
        list.Clear();
    }

private:
    TDoublyList<T> list;
};

#endif
