#pragma once
#include "cust_except.h"
#include <iostream>
#include <fstream>

#define NMAX 10

template <class T>
class Deq {
protected:
    T* data;
    int left_free;
    int occupied;
    int right_free;
    
    void expand_front();
    void expand_back();

public:
    Deq();
    Deq(const Deq& other);
    Deq(T el);
    void operator=(const Deq& other);
    ~Deq();

    bool empty() const;
    void push_front(const T& el);
    void push_back(const T& el);
    T get_front() const;
    T get_back() const;
    void pop_front();
    void pop_back();
    void bottom_to_bottom(Deq& src);
    void top_to_top(Deq& src);
    // Распределяет элементы текущего дека в first и second:
    // если usl(el) == true  -> push_back в first,
    // иначе                 -> push_back в second.
    void split(Deq<T>& first, Deq<T>& second, bool (*usl)(T a));
    // first + second
    friend Deq operator+ (const Deq& first, Deq second);
    friend Deq operator- (const Deq& first, Deq second);
    void operator+= (const Deq& other);
};

class FlDeq : public Deq<float>{
public:
    void sort_up();

    friend std::ostream& operator<<(std::ostream& os, const FlDeq& d);
    friend std::ifstream& operator>>(std::ifstream& is, FlDeq& d);
};

class ChDeq : public Deq<char> {
public: 
    void sort_up();

    friend std::ostream& operator<<(std::ostream& os, const ChDeq& d);
    friend std::ifstream& operator>>(std::ifstream& is, ChDeq& d);
};


#include "deq.tcc"
