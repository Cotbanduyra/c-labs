#pragma once
#include <iostream>

template<class T>
class OneWay{
private:
    struct Elem{
        T data;
        Elem* next;
        Elem();
        Elem(const T& d, Elem* n);
        ~Elem();
    };
    Elem* head;
    Elem* tail;
    size_t len;
public:
    OneWay();
    OneWay(const OneWay<T>& other);
    OneWay(OneWay<T>&& other) noexcept;
    ~OneWay();

    struct one_way_iter{
        Elem* ptr;
        T& operator*() {return ptr->data;}
        one_way_iter& operator++(int) {ptr = ptr->next; return *this;}
        bool operator!=(const one_way_iter& o) {return ptr != o.ptr;}
    };

    size_t getLen() const;
    T& front();
    T& back();
    one_way_iter begin();
    one_way_iter begin() const;
    one_way_iter end();
    one_way_iter end() const;

    void push_back(T const& a);
    void push_front(T const& a);

    void remove(size_t idx);
    int find(T const& a);
    int find_if(bool (*usl)(T a));
    T max();

    T& operator[](size_t idx);
    const T& operator[](size_t idx) const;


    friend std::ostream& operator<< <T> (std::ostream& os, const OneWay<T>& obj);

    friend std::istream& operator>> <T> (std::istream& os, OneWay<T>& obj);
};

#include "forlab11_one.tcc"