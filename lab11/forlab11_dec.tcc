#include "forlab11_dec.h"

template <class T>
void ArrDec<T>::resize()
{
    size_t newCap = capacity * 2;
    T *newData = new T[newCap];
    for (size_t i = 0; i < count; ++i)
        newData[i] = data[(head + i) % capacity];
    delete[] data;
    data = newData;
    capacity = newCap;
    head = 0;
    tail = count;
}

template <class T>
ArrDec<T>::ArrDec(size_t cap) : capacity(cap), head(0), tail(0), count(0) {
    data = new T[cap];
}

template <class T>
ArrDec<T>::ArrDec(const ArrDec<T> &other) : capacity(other.capacity), head(0), tail(other.count), count(other.count) {
    data = new T[capacity];
    for (size_t i = 0; i < count; ++i)
        data[i] = other.data[(other.head + i) % other.capacity];
}

template<class T>
ArrDec<T>::ArrDec(ArrDec<T>&& other) noexcept : data(other.data), capacity(other.capacity), head(other.head), tail(other.tail), count(other.count) {
    other.data = nullptr;
    other.capacity = 0;
    other.count = 0;
    other.head = 0;
    other.tail = 0;
}
template <class T>
ArrDec<T> &ArrDec<T>::operator=(const ArrDec &other){
    if (this != &other)
    {
        T *newData = new T[other.capacity];
        for (size_t i = 0; i < other.count; ++i)
            newData[i] = other.data[(other.head + i) % other.capacity];
        delete[] data;
        data = newData;
        capacity = other.capacity;
        head = 0;
        tail = other.count;
        count = other.count;
    }
    return *this;
}

template <class T>
ArrDec<T>::~ArrDec() { delete[] data; }

// --- добавление ---------------------------------------------------------

template <class T>
void ArrDec<T>::push_back(const T &value)
{
    if (count == capacity)
        resize();
    data[tail] = value;
    tail = (tail + 1) % capacity;
    ++count;
}

template <class T>
void ArrDec<T>::push_front(const T &value)
{
    if (count == capacity)
        resize();
    head = (head - 1 + capacity) % capacity;
    data[head] = value;
    ++count;
}

// --- удаление -----------------------------------------------------------

template <class T>
void ArrDec<T>::pop_back()
{
    if (empty())
        throw std::underflow_error("deque is empty");
    tail = (tail - 1 + capacity) % capacity;
    --count;
}

template <class T>
void ArrDec<T>::pop_front()
{
    if (empty())
        throw std::underflow_error("deque is empty");
    head = (head + 1) % capacity;
    --count;
}

// --- доступ -------------------------------------------------------------

template <class T>
T &ArrDec<T>::front()
{
    if (empty())
        throw std::underflow_error("deque is empty");
    return data[head];
}

template <class T>
const T &ArrDec<T>::front() const
{
    if (empty())
        throw std::underflow_error("deque is empty");
    return data[head];
}

template <class T>
T &ArrDec<T>::back()
{
    if (empty())
        throw std::underflow_error("deque is empty");
    return data[(tail - 1 + capacity) % capacity];
}

template <class T>
const T &ArrDec<T>::back() const
{
    if (empty())
        throw std::underflow_error("deque is empty");
    return data[(tail - 1 + capacity) % capacity];
}

// --- состояние ----------------------------------------------------------

template <class T>
bool ArrDec<T>::empty() const { return count == 0; }

template <class T>
size_t ArrDec<T>::size() const { return count; }

template <class T>
void ArrDec<T>::clear() { head = tail = count = 0; }

// --- индексация ---------------------------------------------------------

template <class T>
T &ArrDec<T>::operator[](size_t i)
{
    return data[(head + i) % capacity];
}

template <class T>
const T &ArrDec<T>::operator[](size_t i) const
{
    return data[(head + i) % capacity];
}