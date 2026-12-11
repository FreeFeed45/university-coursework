//@description definition of our big list's node stores nodes inside aka matrixes to our big list, big list will hold small lists

#ifndef MAINNODE_HPP
#define MAINNODE_HPP
#include "MatrixDoublyLinkedList.hpp"

using namespace std;
// our main node that will be used by our biggest list, aka main list, the node doesnt have anything very unordinary, only thing that can be said is it takes the data by small list's type, so that we can use our insert function to create the small list elements directly inside the mainlist
class MainNode{
	public:
		MatrixDoublyLinkedList* data;
		MainNode *next;
		MainNode *prev;
		
		MainNode(MatrixDoublyLinkedList* data,MainNode *next=NULL,MainNode *prev=NULL);
};


#endif