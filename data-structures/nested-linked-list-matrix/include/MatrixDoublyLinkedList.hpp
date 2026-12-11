//@description this will be our secondary small list, it has function to calculate the average delete row/columns and swap row 

#ifndef MATRIXDOUBLYLINKEDLIST_HPP
#define MATRIXDOUBLYLINKEDLIST_HPP
#include "MatrixNode.hpp"
#include <iostream>
class MatrixDoublyLinkedList {
    private:
        MatrixNode *head;
        double average;
        MatrixNode* FindPreviousByPosition(int index);
        MatrixNode* getNodeAt(int row, int col, int colCount);

    public:
        MatrixNode* getHeadofMatrix();
        double getAverage();
        MatrixDoublyLinkedList();
        void insert(int index, const int& item);
        void deleteRow(int rowIndex);
        void deleteColumn(int colIndex);
        void swapRowAndColumn(int rowIndex, int colIndex);
};

#endif