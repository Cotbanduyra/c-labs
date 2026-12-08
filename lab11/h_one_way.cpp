#pragma once

#include "one_way.h"

template <class T>
One_base<T>::One_base() : data(), next(nullptr) {}

template <class T>
One_base<T>::One_base(T el) : data(el), next(nullptr) {}

template <class T>
One_base<T>::One_base(const One_base& other) : data(other.data), next(nullptr) {
    One_base* src = other.next;
    One_base* dst = this;
    while (src != nullptr) {
        dst->next = new One_base(src->data);
        dst = dst->next;
        src = src->next;
    }
}

template <class T>
void One_base<T>::push_back(T el) {
    One_base* cur = this;
    while (cur->next != nullptr) cur = cur->next;
    cur->next = new One_base(el);
}

template <class T>
void One_base<T>::pop_back() {
    if (next == nullptr) {
        data = T();
        return;
    }
    One_base* cur = this;
    while (cur->next->next != nullptr) {
        cur = cur->next;
    }
    delete cur->next;
    cur->next = nullptr;
}

template<class T>
T One_base<T>::get() const{ return data;}
template<class T>
One_base<T>* One_base<T>::get_next() const{ return next;}

template <class T>
T One_base<T>::get_back() {
    One_base* cur = this;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    return cur->data;
}

template <class T>
T One_base<T>::get_front() {
    return data;
}

template <class T>
void One_base<T>::remove(One_base* node) {
    if (node == nullptr || node->next == nullptr) return;
    One_base* victim = node->next;
    node->next = victim->next;
    delete victim;
    return;
}

template <class T>
void One_base<T>::add_after(One_base* node, T el) {
    if (node == nullptr) return;
    One_base* fresh = new One_base(el);
    fresh->next = node->next;
    node->next = fresh;
}

template<class T>
void One_base<T>::pop_front(){
    One_base<T>* victim = next;
    data  = victim->data;
    next  = victim->next;
    delete victim;
    return;
}

template <class T>
T One_base<T>::get_middle(One_base* node) {
    return node->data;
}

void IntOne::remove_if(bool (*usl)(int a)) {
    if (usl(data)) {
        if (next != nullptr) {
            One_base* victim = next;
            data = victim->get();
            next = victim->get_next();
            delete victim;
        } else {
            data = 0;
            return;
        }
    }

    One_base* cur = this;
    while (cur->get_next() != nullptr) {
        if (usl(cur->get_next()->get())) {
            remove(cur);
        } else {
            cur = cur->get_next();
        }
    }
}


void ChOne::remove_if(bool (*usl)(char a)) {
    if (usl(data)) {
        if (next != nullptr) {
            One_base* victim = next;
            data = victim->get();
            next = victim->get_next();
            delete victim;
        } else {
            data = '\0';
            return;
        }
    }

    One_base* cur = this;
    while (cur->get_next() != nullptr) {
        if (usl(cur->get_next()->get())) {
            remove(cur);
        } else {
            cur = cur->get_next();
        }
    }
}


char ChOne::max() {
    char result = get_front();
    One_base* cur = this;
    while (cur != nullptr) {
        char v = cur->get_front();
        if (v > result) result = v;
        cur = cur->get_next();
    }
    return result;
}

bool IntOne::find_if(bool (*usl)(int a)) {
    bool res = false;
    One_base<int>* cur = this;
    while (cur != nullptr && !res) {
        if (usl(cur->get())) res = true;
        cur = cur->get_next();
    }
    return res;
}

std::ifstream& operator>>(std::ifstream& is, IntOne& o) {
    int x;
    while (is >> x) {
        o.push_back(x);
    }
    o.pop_front();
    return is;
}

std::ostream& operator<<(std::ostream& out, const IntOne& o) {
    const One_base<int>* cur = &o;
    while (cur != nullptr) {
        out << cur->get();
        if (const_cast<One_base<int>*>(cur)->get_next() != nullptr) out << ' ';
        cur = const_cast<One_base<int>*>(cur)->get_next();
    }
    return out;
}

std::ifstream& operator>>(std::ifstream& is, ChOne& o) {
    char c; 
    while (is >> c) {
        o.push_back(c);
    }
    o.pop_front();
    return is;
}

std::ostream& operator<<(std::ostream& out, const ChOne& o) {
    const One_base<char>* cur = &o;
    while (cur != nullptr) {
        out << cur->get();
        cur = const_cast<One_base<char>*>(cur)->get_next();
    }
    return out;
}

template <class T>
void One_base<T>::set(T el){ data = el; return;}

void IntOne::sort_up() {
    if (next == nullptr) return;

    bool swapped = true;
    while (swapped) {
        swapped = false;
        One_base* cur = this;
        while (cur->get_next() != nullptr) {
            One_base* nxt = cur->get_next();
            if (nxt->get() < cur->get()) {
                int tmp = cur->get();
                cur->set(nxt->get());   // нужен set
                nxt->set(tmp);
                swapped = true;
            }
            cur = nxt;
        }
    }
}

void ChOne::sort_up() {
    if (next == nullptr) return;

    bool swapped = true;
    while (swapped) {
        swapped = false;
        One_base* cur = this;
        while (cur->get_next() != nullptr) {
            One_base* nxt = cur->get_next();
            if (nxt->get() < cur->get()) {
                char tmp = cur->get();
                cur->set(nxt->get());   // нужен set
                nxt->set(tmp);
                swapped = true;
            }
            cur = nxt;
        }
    }
}