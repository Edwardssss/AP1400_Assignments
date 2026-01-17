#include "unique_ptr.h"

template <typename T>
UniquePtr<T>::UniquePtr(T* var){
    this->_p = var;
}

template <typename T>
UniquePtr<T>::UniquePtr(){
    this->_p = nullptr;
}

template <typename T>
UniquePtr<T>::~UniquePtr() noexcept{
    if(this->_p){
        delete this->_p;
        this->_p = nullptr;
    }
}

template <typename T>
T* UniquePtr<T>::get(){
    return this->_p;
}

template <typename T>
void UniquePtr<T>::reset(){
    this->_p = nullptr;
}

template <typename T>
void UniquePtr<T>::reset(T* var){
    if(this->_p){
        delete this->_p;
    }
    this->_p = var;
}

template <typename T>
T* UniquePtr<T>::release(){
    T* temp = this->_p;
    this->_p = nullptr;
    return temp;
}

template <typename T>
T& UniquePtr<T>::operator*(){
    return *this->_p;
}

template <typename T>
T* UniquePtr<T>::operator->(){
    return this->_p;
}

template <typename T>
UniquePtr<T>::operator bool() const noexcept{
    return (this->_p) != nullptr;
}

template <typename T>
T* make_unique(const T& data) {
    return new T(data);
}
