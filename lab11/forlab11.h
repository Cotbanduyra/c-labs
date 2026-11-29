#pragma once
#include <iostream>

template <class T>
class OneWay{
private:
    struct Cell{
        Cell* next;
        T data;
    };
    Cell* head_;
    Cell* tail_;
    size_t size;
public:
    
};