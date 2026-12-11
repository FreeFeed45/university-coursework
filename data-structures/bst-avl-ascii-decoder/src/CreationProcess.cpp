/**
* @description Okay, this is THE big boss
first it reads data.txt, every number creates an AVLTree member aka AVL, then we find number's divisors and form our AVL, we insert the formed AVL into a BST
when ready we have a formed AVL, we use it to find the highest leaf count before our AVL is gone, prevents us from adding another function tbh (will need to calculate line's value), 
with the linevalue we got, we get a character and insert into our stringstream sentence, then at the end when data.txt is fully read, we cout it to the screend
*/


#include "CreationProcess.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "BSTTree.hpp"
#include "AVLTree.hpp"


using namespace std;

CreationProcess::CreationProcess(){
    ifstream file("data.txt");
    if (!file.is_open()) {
        throw "Dosya acilamadi!";
    }
    string line;
    stringstream sentence;
    char forAscii;
    int maxLeaf = 0;
    while (getline(file, line)) {
        BSTTree* bst = new BSTTree();
        stringstream ss(line);
        int lineValue;
        int number;
        while(ss >> number){
            AVLTree* avl = new AVLTree();
            avl->AddmainNumber(number);
            for(int i = 2; i<=number/2; i++){
                if(number%i == 0){
                    avl->Add(i);
                }
            }
            bst->Add(avl);
            if(maxLeaf < avl->leafCount(avl->GetRoot())) maxLeaf = avl->leafCount(avl->GetRoot());
        }
        
        lineValue=bst->Height() + maxLeaf;
        if(lineValue==32) sentence << " ";
        else{
            forAscii = 65+lineValue%26;
            sentence << forAscii;
        }
        maxLeaf = 0;
    }
    file.close();
    cout << sentence.str();


}