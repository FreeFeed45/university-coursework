//@description classic node definition v2, our small list's node

#include "MatrixNode.hpp"

MatrixNode::MatrixNode(const int data, MatrixNode *next, MatrixNode *prev) {
    this->data = data;
    this->next = next;
    this->prev = prev;
}