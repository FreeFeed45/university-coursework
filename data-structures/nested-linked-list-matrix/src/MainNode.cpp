//@description classic node definition, our big list's node, it takes the datas as big list's type so we can do insert function

#include "MainNode.hpp"

MainNode::MainNode(MatrixDoublyLinkedList* data, MainNode *next, MainNode *prev) {
    this->data = data;
    this->next = next;
    this->prev = prev;
}