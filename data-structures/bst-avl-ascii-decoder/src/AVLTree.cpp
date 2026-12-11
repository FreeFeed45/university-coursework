/**
* @description Alright, class has all the functions to function as AVLtree, as unique thing it holds main number, number until space in data.txt is 1 tree, tree is made with number's divisors, so it also needs to hold the main number, it also has a function to count leafs so we can calculate value of a line so we can convert the line into a character from ASCII
*/


#include "AVLTree.hpp"
#include <cmath>
#include <iostream>

using namespace std;

AVLNode* AVLTree::SearchAndAdd(AVLNode *subNode,int& item){
    if(subNode == NULL) subNode = new AVLNode(&item);
    else if(item < subNode->data){
    	subNode->left = SearchAndAdd(subNode->left,item);
    
    	if(Height(subNode->left) == Height(subNode->right)+2){
    		if(item < subNode->left->data)
    			subNode = SwapWithLeftChild(subNode);
    		else{
    			subNode->left = SwapWithRightChild(subNode->left);
    			subNode = SwapWithLeftChild(subNode);
    		}
    	}
    }
    else if(item > subNode->data){
    	subNode->right = SearchAndAdd(subNode->right,item);
    
    	if(Height(subNode->right) == Height(subNode->left)+2){
    		if(item > subNode->right->data)
    			subNode = SwapWithRightChild(subNode);
    		else{
    			subNode->right = SwapWithLeftChild(subNode->right);
    			subNode = SwapWithRightChild(subNode);
    		}
    	}
    }
    else;

    subNode->height = Height(subNode);
    return subNode;
}

AVLNode*  AVLTree::SwapWithLeftChild(AVLNode *subNode){
    AVLNode *tmp = subNode->left;
    subNode->left = tmp->right;
    tmp->right = subNode;

    subNode->height = Height(subNode);
    tmp->height = 1+max(Height(tmp->left),subNode->height);

    return tmp;
}

AVLNode* AVLTree::SwapWithRightChild(AVLNode *subNode){
    AVLNode *tmp = subNode->right;
    subNode->right = tmp->left;
    tmp->left = subNode;

    subNode->height = Height(subNode);
    tmp->height = 1+max(Height(tmp->right),subNode->height);

    return tmp;
}

int AVLTree::Height(AVLNode* subNode){
    if(subNode == NULL) return -1;
	return 1+max(Height(subNode->left),Height(subNode->right));
}

int AVLTree::Height(){
    return Height(root);
}

void AVLTree::Add(int& item){
    root = SearchAndAdd(root,item);
}
void AVLTree::AddmainNumber(int mainNumber){
    this->mainNumber=mainNumber;
}
AVLTree::AVLTree(){
	root = NULL;
}

AVLNode* AVLTree::GetRoot(){
    return root;
}

int AVLTree::leafCount(AVLNode* subNode) {
    if (subNode == nullptr) return 0;
    if (subNode->left == nullptr && subNode->right == nullptr) return 1;
    return leafCount(subNode->left) + leafCount(subNode->right);
}