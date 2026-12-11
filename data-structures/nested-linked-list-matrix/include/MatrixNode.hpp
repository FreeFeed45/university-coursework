//@description defining small list's node, each node will hold numbers

#ifndef MATRIXNODE_HPP
#define MATRIXNODE_HPP
using namespace std;
#include <iostream>

class MatrixNode{
	public:
		int data;
		MatrixNode *next;
		MatrixNode *prev;
		
		MatrixNode(const int data, MatrixNode *next = NULL, MatrixNode *prev = NULL);
};

//note, looking back at this i've realised i didnt rly use prev that much, but it made few things like inserting easier so why not lets work with doubly lists

#endif