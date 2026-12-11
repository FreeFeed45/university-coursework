//@description that will be our the biggest node that has matrixes inside, aka the main node

#ifndef MAINDOUBLYLINKEDLIST_HPP 
#define MAINDOUBLYLINKEDLIST_HPP
#include <string>
#include "MainNode.hpp"
class MainDoublyLinkedList { //class has a function that gives a random matrix and another unordinary function that sorts the matrixes by their arithmetic mean
    private:
        MainNode *head;
        std::string filePath;
        MainNode* FindPreviousByPosition(int index);
    public:
        MainDoublyLinkedList();
        MatrixDoublyLinkedList* randomMatrix();
        int MatrixCount;
        MainNode* getHead();
        std::string getFilePath() const;
        void insert(int index, MatrixDoublyLinkedList* item);
        void removeAt(int index);
        void sortByAverage();
};

#endif