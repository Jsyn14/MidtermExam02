//CS372 Midterm Exam Question 2
//Authored by: Jayson Hamilton
//Assisted by: Chatgpt and Replit

#pragma once
#include <cstddef>
#include <stdexcept>
#include <algorithm>
#include <iterator>  // iterator traits

class Vector {
protected:
    int* data;
    size_t _size;
    size_t _capacity;

    virtual void grow() {
        size_t new_capacity = (_capacity == 0) ? 1 : _capacity * 2;
        int* new_data = new int[new_capacity];

        // base impl: for-loop copy
        for (size_t i = 0; i < _size; ++i) new_data[i] = data[i];

        delete[] data;
        data = new_data;
        _capacity = new_capacity;
    }

public:
    Vector() : data(nullptr), _size(0), _capacity(0) {}
    virtual ~Vector() { delete[] data; }

    // Copy constructor
    Vector(const Vector& other) : data(nullptr), _size(0), _capacity(0) {
        if (other._size > 0) {
            _capacity = other._capacity;
            data = new int[_capacity];
            _size = other._size;
            for (size_t i = 0; i < _size; ++i) data[i] = other.data[i];
        }
    }

    // Assignment operator
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            delete[] data; data = nullptr; _size = 0; _capacity = 0;
            if (other._size > 0) {
                _capacity = other._capacity;
                data = new int[_capacity];
                _size = other._size;
                for (size_t i = 0; i < _size; ++i) data[i] = other.data[i];
            }
        }
        return *this;
    }

    void push_back(int value) {
        if (_size >= _capacity) grow();
        data[_size++] = value;
    }

    size_t size()     const { return _size; }
    size_t capacity() const { return _capacity; }

    int& operator[](size_t index) {
        if (index >= _size) throw std::out_of_range("Index out of bounds");
        return data[index];
    }
    const int& operator[](size_t index) const {
        if (index >= _size) throw std::out_of_range("Index out of bounds");
        return data[index];
    }

    // =========================
    //       ITERATORS
    //   (index-backed, not nodes)
    // =========================
    class iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type        = int;
        using difference_type   = std::ptrdiff_t;
        using pointer           = int*;
        using reference         = int&;

        iterator() : vec_(nullptr), idx_(0) {}
        reference operator*()  const { return (*vec_)[idx_]; }    // deref
        pointer   operator->() const { return &(*vec_)[idx_]; }

        // ++it
        iterator& operator++() { ++idx_; return *this; }
        // it++
        iterator operator++(int) { iterator tmp(*this); ++(*this); return tmp; }

        bool operator==(const iterator& rhs) const {
            return vec_ == rhs.vec_ && idx_ == rhs.idx_;
        }
        bool operator!=(const iterator& rhs) const { return !(*this == rhs); }

    private:
        friend class Vector;
        iterator(Vector* v, size_t i) : vec_(v), idx_(i) {}
        Vector* vec_;
        size_t  idx_;
    };

    class const_iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type        = int;
        using difference_type   = std::ptrdiff_t;
        using pointer           = const int*;
        using reference         = const int&;

        const_iterator() : vec_(nullptr), idx_(0) {}
        // allow converting from iterator to const_iterator
        const_iterator(const iterator& it) : vec_(it.vec_), idx_(it.idx_) {}

        reference operator*()  const { return (*vec_)[idx_]; }    // deref
        pointer   operator->() const { return &(*vec_)[idx_]; }

        const_iterator& operator++() { ++idx_; return *this; }     // ++it
        const_iterator  operator++(int) { auto tmp(*this); ++(*this); return tmp; } // it++

        bool operator==(const const_iterator& rhs) const {
            return vec_ == rhs.vec_ && idx_ == rhs.idx_;
        }
        bool operator!=(const const_iterator& rhs) const { return !(*this == rhs); }

    private:
        friend class Vector;
        const_iterator(const Vector* v, size_t i) : vec_(v), idx_(i) {}
        const Vector* vec_;
        size_t        idx_;
    };

    // begin/end for range-based for and STL-style iteration
    iterator       begin()       { return iterator(this, 0); }
    iterator       end()         { return iterator(this, _size); }
    const_iterator begin() const { return const_iterator(this, 0); }
    const_iterator end()   const { return const_iterator(this, _size); }
    const_iterator cbegin() const { return const_iterator(this, 0); }
    const_iterator cend()   const { return const_iterator(this, _size); }
};

// Variants with different grow strategies keep working unchanged
class VectorCopy : public Vector {
protected:
    void grow() override {
        size_t new_capacity = (_capacity == 0) ? 1 : _capacity * 2;
        int* new_data = new int[new_capacity];
        std::copy(data, data + _size, new_data);
        delete[] data; data = new_data; _capacity = new_capacity;
    }
};

class VectorGrow4 : public Vector {
protected:
    void grow() override {
        size_t new_capacity = (_capacity == 0) ? 128 : _capacity * 4;
        int* new_data = new int[new_capacity];
        for (size_t i = 0; i < _size; ++i) new_data[i] = data[i];
        delete[] data; data = new_data; _capacity = new_capacity;
    }
};
