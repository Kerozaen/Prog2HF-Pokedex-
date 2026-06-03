#ifndef NHF2_VECTOR_H
#define NHF2_VECTOR_H

#include <cstddef>

template <typename T>
class Vector {
private:
    T* data;
    size_t capacity;
    size_t current_size;

    void resize() {
        capacity = (capacity == 0) ? 2 : capacity * 2;
        T* temp = new T[capacity];
        for (size_t i = 0; i < current_size; ++i) {
            temp[i] = data[i];
        }
        delete[] data;
        data = temp;
    }

public:
    Vector() : data(nullptr), capacity(0), current_size(0) {}

    ~Vector() { delete[] data; }

    Vector(const Vector& other) : capacity(other.capacity), current_size(other.current_size) {
        data = new T[capacity];
        for (size_t i = 0; i < current_size; ++i) {
            data[i] = other.data[i];
        }
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            delete[] data;
            capacity = other.capacity;
            current_size = other.current_size;
            data = new T[capacity];
            for (size_t i = 0; i < current_size; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    void push_back(const T& value) {
        if (current_size == capacity) {
            resize();
        }
        data[current_size++] = value;
    }

    void erase(size_t index) {
        if (index >= current_size) return;
        for (size_t i = index; i < current_size - 1; ++i) {
            data[i] = data[i + 1];
        }
        current_size--;
    }

    T& operator[](size_t index) { return data[index]; }
    const T& operator[](size_t index) const { return data[index]; }

    size_t size() const { return current_size; }
    bool empty() const { return current_size == 0; }

    T* begin() { return data; }
    T* end() { return data + current_size; }
    const T* begin() const { return data; }
    const T* end() const { return data + current_size; }
};

#endif //NHF2_VECTOR_H
