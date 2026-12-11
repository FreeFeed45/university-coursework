/**
* @description Creation of our bigger tree, uses BSTNODE and holds every line, every line = 1 character
*/


#ifndef BSTTREE_HPP
#define BSTTREE_HPP
#include "BSTNode.hpp"
class BSTTree{
    private:
        BSTNode* root;
        void SearchAndAdd(BSTNode *&subNode, AVLTree* newItem);
        int Height(BSTNode *subNode);
    public:
        BSTTree();
        void Add(AVLTree* newItem);
        int Height();
};

#endif