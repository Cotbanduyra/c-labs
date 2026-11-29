#pragma once
#include <iostream>

template <class T>
class ArrDec {
private:
    T* data;
    size_t capacity;   // реальный размер массива
    size_t head;       // индекс первого элемента
    size_t tail;       // индекс СЛЕДУЮЩЕГО за последним
    size_t count;      // количество элементов
    
    void resize();

public:
    ArrDec(size_t cap = 0);
    ArrDec(const ArrDec<T>& other);
    ArrDec(ArrDec<T>&& other) noexcept;
    ~ArrDec();

    bool empty() const;
    size_t size()  const;
    void clear();

    void push_back(const T& value);
    void push_front(const T& value);
    void pop_back();
    void pop_front();

    T& front();
    const T& front() const;
    T& back();
    const T& back()  const;


    T& operator[](size_t i);
    const T& operator[](size_t i) const;

    ArrDec& operator=(const ArrDec& other);
};

#include "forlab11_dec.tcc"