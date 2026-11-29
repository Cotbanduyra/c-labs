#include "forlab11_one.h"
/////////////// PRIVATE STRUCT //////////////
template<class T>
OneWay<T>::Elem::Elem() : next(nullptr){};

template<class T>
OneWay<T>::Elem::Elem(const T& d, Elem* n) : data(d), next(n){};

template<class T>
OneWay<T>::Elem::~Elem(){};
/////////////// PRIVATE STRUCT END ////////

///////////// CLASSS /////////////////////

template<class T>
OneWay<T>::OneWay() : len(0), head(nullptr), tail(nullptr){}

template<class T>
OneWay<T>::OneWay(const OneWay<T>& other) : len(other.len), head(nullptr), tail(nullptr){
    for (auto p = other.head; p; p = p -> next)
        push_back(p -> data);
    return;
}

template<class T>
OneWay<T>::OneWay(OneWay<T>&& other) noexcept : len(other.len), head(other.head), tail(other.tail){
    other.head = nullptr;
    other.tail = nullptr;
    other.len = 0;
}

template<class T>
OneWay<T>::~OneWay(){
    while (head){
        static Elem* iter;
        iter = head -> next;
        delete head;
        head = iter;
    }
}

template<class T>
OneWay<T>::one_way_iter OneWay<T>::begin(){ return {head}; }

template<class T>
OneWay<T>::one_way_iter OneWay<T>::begin() const { return {head}; }

template<class T>
OneWay<T>::one_way_iter OneWay<T>::end(){ return {tail}; }

template<class T>
OneWay<T>::one_way_iter OneWay<T>::end() const { return {tail}; }

template<class T>
size_t OneWay<T>::getLen() const { return len;}

template<class T>
T& OneWay<T>::front() { return head -> data;}

template<class T>
T& OneWay<T>::back() {return tail -> data;}

template<class T>
void OneWay<T>::push_back(const T& a){
    Elem* temp = new Elem{a, nullptr};
    if (head)
        tail -> next = temp;
    else
        head = temp;
    len++;
    tail = temp;
    return;
}

template<class T>
void OneWay<T>::push_front(const T& a){
    Elem* temp = new Elem{a, nullptr};
    if (head)
        temp -> next = head;
    else
        tail = temp;
    head = temp;
    len++;
    return;
}

template<class T>
void OneWay<T>::remove(size_t idx){
    if (head && idx < len){
        Elem* temp = head;

        if (idx == 0) {
            head = head->next;
            if (!head) tail = nullptr;
            delete temp;
        }else{
        for (size_t i = 0; i + 1 < idx; i++)
            temp = temp->next;

        Elem* victim = temp->next;
        temp->next = victim->next;

        if (victim == tail) tail = temp;

        delete victim;
        }
        len--;
    }
    return;
}

template<class T>
int OneWay<T>::find(T const& k){
    int idx = -1;
    Elem* temp = head;
    for (int i = 0; i < len && idx == -1; i++){
        if (temp->data == k) idx = i;
        else temp = temp->next;
    }
    return idx;
}
template<class T>
int OneWay<T>::find_if(bool (*usl)(T k)){
    int idx = -1;
    Elem* temp = head;
    for (int i = 0; i < len && idx == -1; i++){
        if (usl(temp->data)) idx = i;
        else temp = temp->next;
    }
    return idx;
}

template<class T>
T OneWay<T>::max(){
    auto temp = head;
    T max = temp->data;
    for (int i = 1; i < len; i++){
        if( max < temp->data) max = temp->data;
        temp = temp->next;
    }
    return max;
}


template<class T>
T& OneWay<T>::operator[](size_t idx){
    Elem* temp = head;
    for (int i = 0; i < idx; i++){
        temp = temp->next;
    }
    return temp->data;
}

template<class T>
std::ostream& operator<< (std::ostream& os, const OneWay<T>& obj){
    for (auto i = obj.begin(); i.ptr != nullptr; i++){
        os << *i;
    }
    return os;
}

template<class T>
std::istream& operator>> (std::istream& is, OneWay<T>& obj){
    T temp;
    while (is >> temp)
        obj.push_back(temp);
    return is;
}
///////////// CLASS //////////////////