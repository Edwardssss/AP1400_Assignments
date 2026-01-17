#include "shared_ptr.h"

template <typename T>
SharedPtr<T>::SharedPtr(T* var){
    this->_p = var;
    this->ptr_count = new size_t(1);
}

template <typename T>
SharedPtr<T>::SharedPtr(){
    this->_p = nullptr;
    this->ptr_count = new size_t(1);
}

template <typename T>
SharedPtr<T>::SharedPtr(const SharedPtr& r_ptr){
    this->_p = r_ptr._p;
    this->ptr_count = r_ptr.ptr_count;
    ++*this->ptr_count;
}

template <typename T>
SharedPtr<T>::~SharedPtr() noexcept{
    if(!((this->ptr_count == nullptr) && (this->_p == nullptr))){
        if(*this->ptr_count == 1){
            delete this->ptr_count;
            this->ptr_count = nullptr;
            this->_p = nullptr;
        }
        else{
            --*this->ptr_count;
            this->ptr_count = nullptr;
            this->_p = nullptr;
        }
    }
}

template <typename T>
SharedPtr<T>& SharedPtr<T>::operator=(const SharedPtr& r_ptr){
    if(this->_p == r_ptr._p){
        return *this;
    }
    else{
        this->_p = r_ptr._p;
        this->ptr_count = r_ptr.ptr_count;
        ++*this->ptr_count;
        return *this;
    }
}

template <typename T>
T& SharedPtr<T>::operator*(){
    return *this->_p;
}

template <typename T>
T* SharedPtr<T>::operator->(){
    return this->_p;
}

template <typename T>
SharedPtr<T>::operator bool() const noexcept{
    return (this->_p != nullptr);
}

template <typename T>
T* SharedPtr<T>::get(){
    return this->_p;
}

template <typename T>
void SharedPtr<T>::reset(){
    if(!((this->ptr_count == nullptr) && (this->_p == nullptr))){
        if(*this->ptr_count == 1){
            delete this->ptr_count;
            this->ptr_count = nullptr;
            this->_p = nullptr;
        }
        else{
            --*this->ptr_count;
            this->ptr_count = nullptr;
            this->_p = nullptr;
        }
    }
}

template <typename T>
void SharedPtr<T>::reset(T* var){
    if(this->_p == var){
        return;
    }else{
        if(!((this->ptr_count == nullptr) && (this->_p == nullptr))){
            if(*this->ptr_count == 1){
                delete this->ptr_count;
                this->ptr_count = nullptr;
                this->_p = nullptr;
            }
            else{
                --*this->ptr_count;
                this->ptr_count = nullptr;
                this->_p = nullptr;
            }
        }
    }
    this->_p = var;
    this->ptr_count = new size_t(1);
}

template <typename T>
size_t SharedPtr<T>::use_count(){
    return (this->ptr_count)?(*this->ptr_count):0;
}

template <typename T>
T* make_shared(const T& data) {
    return new T(data);
}
