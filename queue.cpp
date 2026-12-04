// Copied from Project 3
#include <cstdlib> // NULL
#include "queue.h"

// constructor for an (initially) empty queue
Queue::Queue() {
  // Complete this function
  head_ = nullptr;
  tail_ = nullptr;
}

// destructor. releases resources. C++ will call it automatically.
Queue::~Queue() {
  // Complete this function
  while(head_ != nullptr) {
    LocItem* tmp = head_;
    head_ = tmp->next;
    delete tmp;
  }
}

// insert a new Location at the end/back of our list   
void Queue::add_to_back(Location loc) {
   // Complete this function
  LocItem* tmp = new LocItem{loc, nullptr};
  if(head_ == nullptr) {
    head_ = tmp;
    tail_ = tmp;
  } else {
    tail_->next = tmp;
    tail_ = tmp;
  }

}

// return and "remove" the oldest Location not already extracted
// If the queue is empty, return a Location with row and col both set to -1
Location Queue::remove_from_front() {
  // Complete this function
  if(head_ == nullptr) {
    return Location{-1, -1};
  }
  if(head_ == tail_) {
    tail_ = nullptr;
  }
  Location tmp = head_->loc;
  LocItem *tmpI = head_;
  head_ = tmpI->next;
  delete tmpI;
  return tmp;
}

// is this Queue empty? (did we extract everything added?)
// this is complete, you don't need to change it.
bool Queue::is_empty() const {
  // Complete this function
  return head_ == nullptr;

}

