#ifndef SHARED_PTR
#define SHARED_PTR

#include <stdio.h>

template <typename T>
class SharedPtr{
    public:
        SharedPtr();
        SharedPtr(T* var);
        SharedPtr(const SharedPtr& r_ptr);
        ~SharedPtr() noexcept;

        SharedPtr& operator=(const SharedPtr& r_ptr);
        T& operator*();
        T* operator->();
        explicit operator bool() const noexcept;

        T* get();
        void reset();
        void reset(T* var);
        size_t use_count();
    private:
        size_t* ptr_count;
        T* _p;
};

template <typename T>
T* make_shared(T& var);

#endif //SHARED_PTR
