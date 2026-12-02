#include <iostream>
#include "priorityqueue.h"

using namespace std;



int main() {
    PriorityQueue queue;
    queue.add({ {0,0}, nullptr, 13 });
    queue.add({ {0,0}, nullptr, 14 });
    queue.add({ {0,0}, nullptr, 14 });
    queue.add({ {0,0}, nullptr, 14 });
    queue.print();
    queue.remove_next();
    queue.print();
}