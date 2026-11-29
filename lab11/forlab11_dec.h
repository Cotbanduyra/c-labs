#include <stdexcept>
#include <iostream>

template <typename T>
class ArrayDeque {
private:
    T* data;
    size_t capacity;   // реальный размер массива
    size_t head;       // индекс первого элемента
    size_t tail;       // индекс СЛЕДУЮЩЕГО за последним
    size_t count;      // количество элементов

    void resize() {
        size_t newCap = capacity * 2;
        T* newData = new T[newCap];
        for (size_t i = 0; i < count; ++i)
            newData[i] = data[(head + i) % capacity];
        delete[] data;
        data = newData;
        capacity = newCap;
        head = 0;
        tail = count;
    }

public:
    explicit ArrayDeque(size_t cap = 8)
        : capacity(cap), head(0), tail(0), count(0) {
        data = new T[capacity];
    }

    ~ArrayDeque() { delete[] data; }

    // Добавление в конец
    void push_back(const T& value) {
        if (count == capacity) resize();
        data[tail] = value;
        tail = (tail + 1) % capacity;
        ++count;
    }

    // Добавление в начало
    void push_front(const T& value) {
        if (count == capacity) resize();
        head = (head - 1 + capacity) % capacity;
        data[head] = value;
        ++count;
    }

    // Удаление с конца
    void pop_back() {
        if (empty()) throw std::underflow_error("deque is empty");
        tail = (tail - 1 + capacity) % capacity;
        --count;
    }

    // Удаление с начала
    void pop_front() {
        if (empty()) throw std::underflow_error("deque is empty");
        head = (head + 1) % capacity;
        --count;
    }

    T& front() { return data[head]; }
    T& back()  { return data[(tail - 1 + capacity) % capacity]; }

    bool empty() const { return count == 0; }
    size_t size() const { return count; }

    // Доступ по индексу (0 — начало)
    T& operator[](size_t i) {
        return data[(head + i) % capacity];
    }
};