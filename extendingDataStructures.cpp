// extendingDataStructures.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <stdexcept>


template <typename T>
class Queue {
private:
    T* data;
    size_t capacity;
    size_t count;
    size_t front_idx;
    size_t back_idx;

    void resize() {
        size_t new_cap = capacity * 2;
        T* new_data = new T[new_cap];

        // Copy in FIFO order
        for (size_t i = 0; i < count; i++)
            new_data[i] = data[(front_idx + i) % capacity];

        delete[] data;
        data = new_data;
        capacity = new_cap;
        front_idx = 0;
        back_idx = count;
    }

public:
    Queue(size_t init_cap = 8)
        : capacity(init_cap), count(0), front_idx(0), back_idx(0) {
        data = new T[capacity];
    }

    ~Queue() { delete[] data; }

    void push(const T& value) {
        if (count == capacity) resize();
        data[back_idx] = value;
        back_idx = (back_idx + 1) % capacity;
        count++;
    }

    void pop() {
        if (count == 0) throw std::out_of_range("Queue is empty");
        front_idx = (front_idx + 1) % capacity;
        count--;
    }

    T& front() {
        if (count == 0) throw std::out_of_range("Queue is empty");
        return data[front_idx];
    }

    bool empty() const { return count == 0; }
    size_t size() const { return count; }
};


template <typename T>
class Quack {
private:
    T* data;
    size_t capacity;
    size_t count;
    size_t front_idx; // points to first element
    size_t back_idx;  // points to one past last element

    void resize() {
        size_t new_cap = capacity * 2;
        T* new_data = new T[new_cap];

        for (size_t i = 0; i < count; i++)
            new_data[i] = data[(front_idx + i) % capacity];

        delete[] data;
        data = new_data;
        capacity = new_cap;
        front_idx = 0;
        back_idx = count;
    }

public:
    Quack(size_t init_cap = 8)
        : capacity(init_cap), count(0), front_idx(0), back_idx(0) {
        data = new T[capacity];
    }

    ~Quack() { delete[] data; }

    void push_front(const T& value) {
        if (count == capacity) resize();
        front_idx = (front_idx + capacity - 1) % capacity;
        data[front_idx] = value;
        count++;
    }

    void push_back(const T& value) {
        if (count == capacity) resize();
        data[back_idx] = value;
        back_idx = (back_idx + 1) % capacity;
        count++;
    }

    void pop_front() {
        if (count == 0) throw std::out_of_range("Quack is empty");
        front_idx = (front_idx + 1) % capacity;
        count--;
    }

    void pop_back() {
        if (count == 0) throw std::out_of_range("Quack is empty");
        back_idx = (back_idx + capacity - 1) % capacity;
        count--;
    }

    T& front() {
        if (count == 0) throw std::out_of_range("Quack is empty");
        return data[front_idx];
    }

    T& back() {
        if (count == 0) throw std::out_of_range("Quack is empty");
        return data[(back_idx + capacity - 1) % capacity];
    }

    bool empty() const { return count == 0; }
    size_t size() const { return count; }
};




int main() {
    Queue<int> q;
    q.push(10);
    q.push(20);
    q.push(30);

    std::cout << "Queue front: " << q.front() << "\n";
    q.pop();
    std::cout << "Queue front after pop: " << q.front() << "\n";

    Quack<std::string> dq;
    dq.push_back("world");
    dq.push_front("hello");

    std::cout << "Deque front: " << dq.front() << "\n";
    std::cout << "Deque back: " << dq.back() << "\n";

    dq.pop_front();
    std::cout << "Deque front after pop_front: " << dq.front() << "\n";

    return 0;
}

