/**
* @description This is pretty much regular BSTTree, only unique thing is we take newitem in AVLTree type, one of our leaf is an AVLtree, if we need the main number we can go to its mainnumber to find it
*/


#include "BSTTree.hpp"
#include <cmath>
#include <iostream>

using namespace std;


void BSTTree::SearchAndAdd(BSTNode *&subNode, AVLTree* newItem){
    if(subNode == NULL) subNode = new BSTNode(newItem);
    else if(newItem->mainNumber < subNode->data.mainNumber)
    	SearchAndAdd(subNode->left,newItem);
    else if(newItem->mainNumber > subNode->data.mainNumber)
    	SearchAndAdd(subNode->right,newItem);
    else return;
}

int BSTTree::Height(BSTNode *subNode){
    if(subNode == NULL) return -1;
    return 1+max(Height(subNode->left),Height(subNode->right));
}

void BSTTree::Add(AVLTree* newItem){
    SearchAndAdd(root,newItem);
}

int BSTTree::Height(){
	return Height(root);
}

BSTTree::BSTTree(){
	root = NULL;
}