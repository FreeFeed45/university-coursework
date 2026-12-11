//@description our main class definition which the user will see everything basically, it has everything needed in the project and it uses the other lists to make these functions come real

#ifndef MENU_HPP
#define MENU_HPP

#include "MainDoublyLinkedList.hpp"
class Menu{
    public:
    int selected;
    void print();
    int selectedRow;
    int selectedColumn;
    bool nodeSearchingOff;
    bool columnSearchingOff;
    bool rowSearchingOff;
    Menu();
    MainDoublyLinkedList* mainList;
    string centerText(string tmpText);
    void printMatrixRow(int CurrentRow, int startRow, int Row, int Column, MatrixNode*& itrMatrix, bool padForBox);
    void sortMatrixesByAverage();
    bool askUserandGetDone();
    ~Menu();
};

#endif