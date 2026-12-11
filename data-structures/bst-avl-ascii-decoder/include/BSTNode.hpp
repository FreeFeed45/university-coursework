/**
* @description Node creation of our bigger tree, BST tree, typical Node creation, we use AVLTREE as variable type to store data so we can include our tree directly from Add function
*/


#ifndef BSTNode_HPP
#define BSTNode_HPP
#include <iostream>
#include "AVLTree.hpp"

struct BSTNode{
    AVLTree data;
    BSTNode *left;
    BSTNode *right;

    BSTNode(AVLTree*vr, BSTNode *sl=NULL, BSTNode *sg=NULL);

};

#endif