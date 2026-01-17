#ifndef UNIQUE_PTR
#define UNIQUE_PTR

template <typename T>
class UniquePtr{
    public:
        UniquePtr();
        UniquePtr(T* var);
        ~UniquePtr() noexcept;
        UniquePtr(const UniquePtr&) = delete;

        UniquePtr& operator=(const UniquePtr&) = delete;
        T& operator*();
        T* operator->();
        explicit operator bool() const noexcept;

        T* get();
        void reset();
        void reset(T* var);
        T* release();

    private:
        T* _p;
};

template <typename T>
T* make_unique(const T& var);



#endif //UNIQUE_PTR
