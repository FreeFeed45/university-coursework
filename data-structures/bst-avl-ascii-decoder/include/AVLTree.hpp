/**
* @description That's our smaller tree, uses AVLNode, holds divisions of a number
*/


#ifndef AVLTREE_HPP
#define AVLTREE_HPP
#include "AVLNode.hpp"

class AVLTree{
    private:
        AVLNode* root;
        AVLNode* SearchAndAdd(AVLNode *subNode,int& item);
        AVLNode* SwapWithLeftChild(AVLNode *subNode);
        AVLNode* SwapWithRightChild(AVLNode *subNode);
        int Height(AVLNode* subNode);
    public:
    int mainNumber;
    AVLTree();
    int Height();
    void Add(int& item);
    void AddmainNumber(int mainNumber);
    AVLNode* GetRoot();
    int leafCount(AVLNode* node);
};

#endif