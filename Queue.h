#ifndef QUEUE_H
#define QUEUE_H

class Queue {
private:
    int* data;
    int front;
    int rear;
    int count;
    int capacity;

    void grow() {
        int* temp = new int[this->capacity * 2];
        for (int i = 0; i < this->count; i++) {
            temp[i] = this->data[(this->front + i) % this->capacity];
        }
        delete[] this->data;
        this->data = temp;
        this->front = 0;
        this->rear = this->count;
        this->capacity = this->capacity * 2;
    }

public:
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    Queue() {
        this->capacity = 50;
        this->data = new int[this->capacity];
        this->front = 0;
        this->rear = 0;
        this->count = 0;
    }

    ~Queue() {
        delete[] this->data;
    }

    bool isEmpty() {
        return this->count == 0;
    }

    int getCount() {
        return this->count;
    }

    void enqueue(int value) {
        if (this->count == this->capacity) {
            this->grow();
        }
        this->data[this->rear] = value;
        this->rear = (this->rear + 1) % this->capacity;
        this->count++;
    }

    int dequeue() {
        if (this->isEmpty()) {
            return -1;
        }
        int value = this->data[this->front];
        this->front = (this->front + 1) % this->capacity;
        this->count--;
        return value;
    }

    int peek() {
        if (this->isEmpty()) {
            return -1;
        }
        return this->data[this->front];
    }
};

#endif
