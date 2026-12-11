/**
* @description Still a basic Node definition, gives us ability to go to tree's right and left leafs
*/



#include "BSTNode.hpp"

BSTNode::BSTNode(AVLTree* vr, BSTNode *sl, BSTNode *sg){
    data = *vr;
	left = sl;
	right = sg;
}