/**
* @description We create our AVL's Node here, typical node creation, we also have height to directly edit it from "searchandadd" function later on
*/




#ifndef AVLNODE_HPP
#define AVLNODE_HPP

#include <iostream>

struct AVLNode{
    int data;
    AVLNode *left;
    AVLNode *right;
    int height;

    AVLNode(int* vr, AVLNode *sl=NULL, AVLNode *sg=NULL);

};

#endif