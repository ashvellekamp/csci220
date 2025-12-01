/*
 * stack-stage3.h
 *
 * Implements a simple stack class using dynamic arrays.
 * This may be implemented in 3 stages:
 *   Stage 1: non-template stack class storing strings,
 *            unsafe copies/assignments
 *   Stage 2: template stack class, unsafe copies/assignments
 *   Stage 3: template stack class, safe copies/assignments
 *
 * Note: no underflow detection is performed.  Performing pop() or top()
 * on an empty stack results in undefined behavior (possibly crashing your
 * program)!
 *
 * Author: Your Name
 */

#ifndef _STACK_H
#define _STACK_H

// To start stage 2, you probably want to copy all of your code from
// stack-stage1.h and stack-stage1.cpp in place of this comment.

/***
 * DO NOT put unscoped 'using namespace std;' in header files!
 * Instead use the std:: prefix where required in class definitions, as
 * demonstrated in the stack starter code for stage1.
 */

#include <cstddef>  

template <typename T>
class stack {
  public:
    stack()
      : _data(nullptr), _capacity(4), _size(0)
    {
        _data = new T[_capacity];
    }

    stack(const stack& other)
      : _data(nullptr), _capacity(0), _size(0)
    {
        _copy_from(other);
    }

    stack& operator=(const stack& other) {
        if (this != &other) {
            delete[] _data;         
            _data = nullptr;
            _capacity = 0;
            _size = 0;

            _copy_from(other);      
        }
        return *this;
    }

    ~stack() {
        delete[] _data;
    }

    T& top() {
        return _data[_size - 1];
    }

    const T& top() const {
        return _data[_size - 1];
    }

    void push(const T& value) {
        if (_size == _capacity) {
            std::size_t new_capacity = (_capacity == 0 ? 1 : _capacity * 2);
            T* new_data = new T[new_capacity];

            for (std::size_t i = 0; i < _size; ++i) {
                new_data[i] = _data[i];
            }

            delete[] _data;
            _data = new_data;
            _capacity = new_capacity;
        }

        _data[_size++] = value;
    }

    void pop() {
        if (_size > 0) {
            --_size;
        }
    }

    std::size_t size() const { return _size; }
    bool is_empty() const { return _size == 0; }

  private:
    void _copy_from(const stack& other) {
        _capacity = other._capacity;
        _size = other._size;
        _data = new T[_capacity];

        for (std::size_t i = 0; i < _size; ++i) {
            _data[i] = other._data[i];
        }
    }

    T* _data;
    std::size_t _capacity;
    std::size_t _size;
};


#endif
