/*
priorityqueue.cpp

*/
#include <cstdlib> // NULL
#include "priorityqueue.h"
#include <cmath>
#include <iostream>
using namespace std;


// constructor for an (initially) empty queue
PriorityQueue::PriorityQueue() {
    // Complete this function
}

// destructor. releases resources. C++ will call it automatically.
PriorityQueue::~PriorityQueue() {

}

// insert a new cell and sort

// (index - 1)/2 is the parent of index
void PriorityQueue::add(Cell c) {
    // Complete this function

    int j = (int)queue.size(); // The one was just added

    queue.push_back(c);

    while (j > 0 && queue[(j - 1) / 2].priority > queue[j].priority) {
        swap(j, (j - 1) / 2);
        j = (j - 1) / 2;
    }
}

// return and "remove" the highest priority Cell. If none exists returns a nullptr
Cell PriorityQueue::remove_next() {
    // Complete this function
    if (queue.size() == 0) return { {-1,-1}, nullptr, -1 };
    Cell temp = queue[0];
    // save the top
    // swap top and bottom
    // then remove bottom
    // bubble down
    swap(0, (int)queue.size() - 1);
    queue.pop_back();

    int j = 0;
    while (j * 2 + 1 < queue.size()) {
        if (j * 2 + 2 < queue.size()) {
            if (queue[j * 2 + 1].priority < queue[j * 2 + 2].priority) {
                if (queue[j * 2 + 1].priority < queue[j].priority) {
                    swap(j, j * 2 + 1);
                    j = j * 2 + 1;
                }
                else {
                    break;
                }
            }
            else {
                if (queue[j * 2 + 2].priority < queue[j].priority) {
                    swap(j, j * 2 + 2);
                    j = j * 2 + 2;
                }
                else {
                    break;
                }
            }
        }
        else if (queue[j * 2 + 1].priority < queue[j].priority) {
            swap(j, j * 2 + 1);
            j = j * 2 + 1;
        }
        else {
            break;
        }
    }
    return temp;
}

// is this Queue empty? (did we extract everything added?)
bool PriorityQueue::is_empty() const {
    // Complete this function
    if (queue.empty()) return true;
    return false;

}

void PriorityQueue::swap(int i, int j) {
    Cell temp = queue[j];
    queue[j] = queue[i];
    queue[i] = temp;
}

void PriorityQueue::print() const {
    cout << "Print Queue:\n";
    //number of rows is (log(size))
    int SPACE = 4;
    for (int i = 0; i < (queue.size()); ++i) {
        cout << queue[i].priority;
    }

}


void PriorityQueue::whitespace(int x) const {
    for (int i = 0; i < x; ++i)
    {
        cout << ' ';
    }
}