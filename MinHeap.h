#ifndef MINHEAP_H
#define MINHEAP_H

class MinHeap {
private:
    int* nodes;
    double* keys;
    int count;
    int capacity;

    void grow() {
        int* newNodes = new int[this->capacity * 2];
        double* newKeys = new double[this->capacity * 2];
        for (int i = 0; i < this->count; i++) {
            newNodes[i] = this->nodes[i];
            newKeys[i] = this->keys[i];
        }
        delete[] this->nodes;
        delete[] this->keys;
        this->nodes = newNodes;
        this->keys = newKeys;
        this->capacity = this->capacity * 2;
    }

    void swapItems(int i, int j) {
        int tempNode = this->nodes[i];
        this->nodes[i] = this->nodes[j];
        this->nodes[j] = tempNode;
        double tempKey = this->keys[i];
        this->keys[i] = this->keys[j];
        this->keys[j] = tempKey;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (this->keys[index] < this->keys[parent]) {
                this->swapItems(index, parent);
                index = parent;
            }
            else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;
            if (left < this->count && this->keys[left] < this->keys[smallest]) {
                smallest = left;
            }
            if (right < this->count && this->keys[right] < this->keys[smallest]) {
                smallest = right;
            }
            if (smallest == index) {
                break;
            }
            this->swapItems(index, smallest);
            index = smallest;
        }
    }

public:
    MinHeap(const MinHeap&) = delete;
    MinHeap& operator=(const MinHeap&) = delete;

    MinHeap() {
        this->capacity = 50;
        this->nodes = new int[this->capacity];
        this->keys = new double[this->capacity];
        this->count = 0;
    }

    ~MinHeap() {
        delete[] this->nodes;
        delete[] this->keys;
    }

    bool isEmpty() {
        return this->count == 0;
    }

    int getCount() {
        return this->count;
    }

    void push(int node, double key) {
        if (this->count == this->capacity) {
            this->grow();
        }
        this->nodes[this->count] = node;
        this->keys[this->count] = key;
        this->heapifyUp(this->count);
        this->count++;
    }

    bool pop(int &node, double &key) {
        if (this->isEmpty()) {
            return false;
        }
        node = this->nodes[0];
        key = this->keys[0];
        this->count--;
        this->nodes[0] = this->nodes[this->count];
        this->keys[0] = this->keys[this->count];
        this->heapifyDown(0);
        return true;
    }
};

#endif
