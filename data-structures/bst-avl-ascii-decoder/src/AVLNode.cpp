/**
* @description Still a basic Node definition, gives us ability to go to tree's right and left leafs
*/



#include "AVLNode.hpp"

AVLNode::AVLNode(int* vr, AVLNode *sl, AVLNode *sg){
    data = *vr;
	left = sl;
	right = sg;
	height=0;
}