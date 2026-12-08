#pragma once

#include "cust_except.h"
#include <iostream>
#include <fstream>

template <class T>
class One_base {
protected:
    T data;
    One_base* next;
public:
    One_base();
    One_base(T el);
    One_base(const One_base& other);

    void set(T el);

    T get() const;
    void push_back(T el);
    void pop_back();
    void pop_front();
    void add_after(One_base* node, T el);
    One_base* get_next() const;
    T get_back();
    T get_front();
    T get_middle(One_base* node);
    void remove(One_base* node);

};


class ChOne : public One_base<char> {
public:
    char max();// \0 if not found
    void remove_if(bool (*usl)(char a));
    void sort_up();

    friend std::ifstream& operator>>(std::istream& in, ChOne& o);
    friend std::ostream& operator<<(std::ostream& out, const ChOne& o);
};

class IntOne : public One_base<int> {
public:
    bool find_if(bool (*usl)(int a));
    void remove_if(bool (*usl)(int a));
    void sort_up();

    friend std::ifstream& operator>>(std::istream& in, IntOne& o);
    friend std::ostream& operator<<(std::ostream& out, const IntOne& o);
};


#include "one_way.tcc"


