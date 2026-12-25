#include <iostream>
#include <utility>

template<typename T>
class MyUniquePtr {
private:
    T* ptr;

public:
    MyUniquePtr(T* p = nullptr) {
        ptr = p;
    }

    ~MyUniquePtr() {
        delete ptr;
    }

    MyUniquePtr(const MyUniquePtr& other) = delete;
    MyUniquePtr& operator=(const MyUniquePtr& other) = delete;

    MyUniquePtr(MyUniquePtr&& other) noexcept {
        ptr = other.ptr;
        other.ptr = nullptr;
    }

    MyUniquePtr& operator=(MyUniquePtr&& other) noexcept {
        if (this != &other) {
            delete ptr;

            ptr = other.ptr;
            other.ptr = nullptr;
        }

        return *this;
    }

    T* get() const {
        return ptr;
    }

    T* release() {
        T* temp = ptr;
        ptr = nullptr;
        return temp;
    }

    void reset(T* p = nullptr) {
        if (ptr != p) {
            delete ptr;
            ptr = p;
        }
    }

    T& operator*() const {
        return *ptr;
    }

    T* operator->() const {
        return ptr;
    }

    explicit operator bool() const {
        return ptr != nullptr;
    }
};

int main() {

    MyUniquePtr<int> p1(new int(10));

    std::cout << "Address: " << p1.get() << '\n';
    std::cout << "Value: " << *p1 << '\n';

    *p1 += 10;

    std::cout << "Updated value: " << *p1 << '\n';

    MyUniquePtr<int> p2 = std::move(p1);

    std::cout << "Address of p1: " << p1.get() << '\n';
    std::cout << "Address of p2: " << p2.get() << '\n';

    if (p2) {
        std::cout << "Pointer is not empty\n";
    }
}
