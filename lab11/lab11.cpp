#include "forlab11_one.h"
#include <iostream>

int main(){
    OneWay<char> arr;
    std::cin >> arr;
    ///*
    if ('A' <= arr.max() <= 'z'){
        int idx;
        while (-1 != (idx = arr.find_if([](char a){return ( 33 <= a && a <= 47) || (58 <= a && a <= 64); })))
            arr.remove(idx);
    }
    //*/
    std::cout << arr;
    return 0;
}