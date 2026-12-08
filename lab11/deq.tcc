#pragma once

#include "deq.h"

template <class T>
void Deq<T>::expand_front() {
    int old_size = left_free + occupied + right_free;
    int new_size = old_size + NMAX;
    T* new_data = new T[new_size];

    int new_left_free = left_free + NMAX;
    for (int i = 0; i < occupied; ++i) {
        new_data[new_left_free + i] = data[left_free + i];
    }

    delete[] data;
    data = new_data;
    left_free = new_left_free;
    right_free = right_free;
}

template <class T>
void Deq<T>::expand_back() {
    int old_size = left_free + occupied + right_free;
    int new_size = old_size + NMAX;
    T* new_data = new T[new_size];

    for (int i = 0; i < occupied; ++i) {
        new_data[left_free + i] = data[left_free + i];
    }

    delete[] data;
    data = new_data;
    left_free = left_free;
    right_free = right_free + NMAX;
}

template <class T>
Deq<T>::Deq() : left_free(0), occupied(0), right_free(NMAX) {
    data = new T[NMAX];
}

template <class T>
Deq<T>::Deq(const Deq& other)
    : left_free(other.left_free),
      occupied(other.occupied),
      right_free(other.right_free) {
    int size = left_free + occupied + right_free;
    data = new T[size];
    for (int i = 0; i < size; ++i) {
        data[i] = other.data[i];
    }
}

template <class T>
void Deq<T>::operator=(const Deq& other) {
    if (this != &other) {
        delete[] data;
        left_free = other.left_free;
        occupied = other.occupied;
        right_free = other.right_free;
        int size = left_free + occupied + right_free;
        data = new T[size];
        for (int i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }
    return;
}

template <class T>
Deq<T>::~Deq() {
    delete[] data;
}

template <class T>
void Deq<T>::push_front(const T& el) {
    if (left_free == 0) {
        expand_front();
    }
    --left_free;
    ++occupied;
    data[left_free] = el;
}

template <class T>
void Deq<T>::push_back(const T& el) {
    if (right_free == 0) {
        expand_back();
    }
    int idx = left_free + occupied;
    data[idx] = el;
    ++occupied;
    --right_free;
}

template <class T>
Deq<T> operator+(const Deq<T>& first, Deq<T> second) {
    Deq<T> result(first);
    while (!second.empty()) {
        result.push_back(second.get_front());
        second.pop_front();
    }
    return result;
}

template <class T>
void Deq<T>::operator+=(const Deq& other) {
    Deq<T> tmp(other);
    while (!tmp.empty()) {
        push_back(tmp.get_front());
        tmp.pop_front();
    }
}

template <class T>
Deq<T> operator-(const Deq<T>& first, Deq<T> second) {
    Deq<T> result(first);            // копия first
    while (!second.empty()) {
        result.push_front(second.get_back());
        second.pop_back();
    }
    return result;
}

template <class T>
Deq<T>::Deq(T el) : left_free(0), occupied(1), right_free(NMAX - 1) {
    data = new T[NMAX];
    data[0] = el;
}

template <class T>
T Deq<T>::get_front() const {
    if (this -> empty()) throw EmptyStruct();
    return data[left_free];
}

template <class T>
T Deq<T>::get_back() const {
    if (this -> empty()) throw EmptyStruct();
    return data[left_free + occupied - 1];
}

template <class T>
void Deq<T>::pop_front() {
    if (this -> empty()) throw EmptyStruct();
    ++left_free;
    --occupied;
}

template <class T>
void Deq<T>::pop_back() {
    if (this -> empty()) throw EmptyStruct();
    --occupied;
    ++right_free;
}

template <class T>
void Deq<T>::split(Deq<T>& first, Deq<T>& second, bool (*usl)(T a)) {
    for (int i = 0; i < occupied; ++i) {
        T el = data[left_free + i];
        if (usl(el)) {
            first.push_back(el);
        } else {
            second.push_back(el);
        }
    }
}
template <class T>
bool Deq<T>::empty() const{
    return this->occupied == 0;
}

template <class T>
void Deq<T>::top_to_top(Deq<T>& src) {
    while (!src.empty()) {
        push_front(src.get_front());
        src.pop_front();
    }
}

template <class T>
void Deq<T>::bottom_to_bottom(Deq<T>& src) {
    while (!src.empty()) {
        push_back(src.get_back());
        src.pop_back();
    }
}

std::ostream& operator<<(std::ostream& os, const FlDeq& d) {
    for (int i = 0; i < d.occupied; ++i) {
        os << d.data[d.left_free + i] << " ";
    }
    return os;
}

std::ifstream& operator>>(std::ifstream& is, FlDeq& d) {
    float x;
    while(is >> x) {
        d.push_back(x);
    }
    return is;
}



std::ostream& operator<<(std::ostream& os, const ChDeq& d) {
    for (int i = 0; i < d.occupied; ++i) {
        os << d.data[d.left_free + i] << " ";
    }
    return os;
}

std::ifstream& operator>>(std::ifstream& is, ChDeq& d) {
    char x;
    while(is >> x) {
        d.push_back(x);
    }
    return is;
}

void FlDeq::sort_up() {
    if (occupied < 2) return;
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (int i = 0; i < occupied - 1; ++i) {
            if (data[left_free + i + 1] < data[left_free + i]) {
                float tmp = data[left_free + i];
                data[left_free + i] = data[left_free + i + 1];
                data[left_free + i + 1] = tmp;
                swapped = true;
            }
        }
    }
}

void ChDeq::sort_up() {
    if (occupied < 2) return;
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (int i = 0; i < occupied - 1; ++i) {
            if (data[left_free + i + 1] < data[left_free + i]) {
                char tmp = data[left_free + i];
                data[left_free + i] = data[left_free + i + 1];
                data[left_free + i + 1] = tmp;
                swapped = true;
            }
        }
    }
}