#ifndef STACK_H
#define STACK_H

class Stack {
private:
    int* data;
    int top;
    int capacity;

    void grow() {
        int* temp = new int[this->capacity * 2];
        for (int i = 0; i <= this->top; i++) {
            temp[i] = this->data[i];
        }
        delete[] this->data;
        this->data = temp;
        this->capacity = this->capacity * 2;
    }

public:
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    Stack() {
        this->capacity = 50;
        this->data = new int[this->capacity];
        this->top = -1;
    }

    ~Stack() {
        delete[] this->data;
    }

    bool isEmpty() {
        return this->top == -1;
    }

    int getCount() {
        return this->top + 1;
    }

    void push(int value) {
        if (this->top == this->capacity - 1) {
            this->grow();
        }
        this->top++;
        this->data[this->top] = value;
    }

    int pop() {
        if (this->isEmpty()) {
            return -1;
        }
        int value = this->data[this->top];
        this->top--;
        return value;
    }

    int peek() {
        if (this->isEmpty()) {
            return -1;
        }
        return this->data[this->top];
    }
};

#endif
