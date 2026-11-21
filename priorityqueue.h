/*
priorityqueue.h
based on codio project
*/

#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H
#include "location.h"
#include <vector>


struct Cell {
	Location loc;
	Cell* prev; // pointer to previous cell for backtrack
	double priority; // priority of this cell
};

// a class that stores Locations

class PriorityQueue {
public: // API:

	PriorityQueue();

	~PriorityQueue();

	// insert a new Cell to heap and place it in correct priority position
	void add(Cell c);

	// remove and return lowest priority (one thats closest)
	Cell remove_next();

	// is this Queue empty? (in O(1))
	bool is_empty() const;

	// for debug purposes
	void print() const;

private:
	std::vector<Cell> queue;

	void swap(int i, int j);

	void whitespace(int x) const;
};

#endif
