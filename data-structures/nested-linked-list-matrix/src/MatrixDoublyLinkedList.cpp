//@description this is our small list, it has few unordinary functions such as deleting row/columns swapping them and getting average of a matrix rest are typical list functions

#include "MatrixDoublyLinkedList.hpp"

using namespace std;

    MatrixNode* MatrixDoublyLinkedList::FindPreviousByPosition(int index) {
    MatrixNode *prv = head;
    int i = 1;
    for (MatrixNode *itr = head; itr->next != NULL && i != index; itr = itr->next, i++) {
        prv = prv->next;
    }
    return prv;
}
    MatrixDoublyLinkedList::MatrixDoublyLinkedList() {
        head = NULL;
        average = 0.0;
    }
    MatrixNode* MatrixDoublyLinkedList::getHeadofMatrix() { 
        return head; //head was private, no longer a problem
    }
    
    double MatrixDoublyLinkedList::getAverage() {  //skips first 2 nodes cuz they store the row and the column, then adds up every number and divides by size to get the average
        double tmpsums = 0;
        double size = 0;
        for(MatrixNode* itr = head->next->next; itr!=NULL; itr=itr->next) {
            size++;
            tmpsums = itr->data + tmpsums;
        }       
        average = tmpsums / size;
        return average; //average is double also
}
    void MatrixDoublyLinkedList::insert(int index, const int& item) {
    if (index == 0) {
        head = new MatrixNode(item, head);
        if (head->next != NULL) head->next->prev = head;
    }
    else {
        MatrixNode *prv = FindPreviousByPosition(index);
        prv->next = new MatrixNode(item, prv->next, prv);
        if (prv->next->next != NULL)
            prv->next->next->prev = prv->next;
    }
}
    void MatrixDoublyLinkedList::deleteRow(int rowIndex) { //deletes the row if wanted
    if (head == NULL || head->next == NULL) {
        return;
    }
    int rowCount = head->data;
    int colCount = head->next->data;
    if (rowIndex < 0 || rowIndex >= rowCount || rowCount <= 1) {
        return;
    }

    MatrixNode *prevNode = head->next;
    for (int i = 0; i < rowIndex * colCount && prevNode != NULL; i++) {
        prevNode = prevNode->next;
    }
    if (prevNode == NULL) {
        return;
    }

    MatrixNode *curr = prevNode->next;
    for (int i = 0; i < colCount && curr != NULL; i++) {
        MatrixNode *toDelete = curr;
        curr = curr->next;
        delete toDelete;
    }
    prevNode->next = curr;
    if (curr != NULL) {
        curr->prev = prevNode;
    }
    head->data = rowCount - 1;
}
void MatrixDoublyLinkedList::deleteColumn(int colIndex) { //deletes the column if wanted
    if (head == NULL || head->next == NULL) {
        return;
    }
    int rowCount = head->data;
    int colCount = head->next->data;
    if (colIndex < 0 || colIndex >= colCount || colCount <= 1) {
        return;
    }

    MatrixNode* prevNode = head->next;
    for (int r = 0; r < rowCount; r++) {
        for (int c = 0; c < colIndex && prevNode != NULL; c++) {
            prevNode = prevNode->next;
        }
        if (prevNode == NULL || prevNode->next == NULL) {
            break;
        }

        MatrixNode* toDelete = prevNode->next;
        prevNode->next = toDelete->next;
        if (toDelete->next != NULL) {
            toDelete->next->prev = prevNode;
        }
        delete toDelete;

        for (int c = colIndex; c < colCount - 1 && prevNode != NULL; c++) {
            prevNode = prevNode->next;
        }
    }
    head->next->data = colCount - 1;
}
void MatrixDoublyLinkedList::swapRowAndColumn(int rowIndex, int colIndex) { // it uses tmp variable and due to that it can swap 2 elements at the same time without losing one, and with simple for cycle we get to swap the row and column as wanted
    if (head == NULL || head->next == NULL) {
        return;
    }
    int rowCount = head->data;
    int colCount = head->next->data;
    if (rowCount != colCount || rowIndex < 0 || rowIndex >= rowCount || colIndex < 0 || colIndex >= colCount) {
        return;
    }

    int N = rowCount;

    for (int i = 0; i < N; i++) {
        if (i == rowIndex || i == colIndex) {
            continue;
        }
        MatrixNode* rowNode = getNodeAt(rowIndex, i, N);
        MatrixNode* colNode = getNodeAt(i, colIndex, N);

        int tmp = rowNode->data;
        rowNode->data = colNode->data;
        colNode->data = tmp;
    }


    if (rowIndex != colIndex) {
        MatrixNode* rowMid = getNodeAt(rowIndex, rowIndex, N); 
        MatrixNode* intersect = getNodeAt(rowIndex, colIndex, N);
        MatrixNode* colMid = getNodeAt(colIndex, colIndex, N); 

        int oldRowVal = rowMid->data;       
        int oldIntersect = intersect->data; 
        int oldColVal = colMid->data;       

        rowMid->data = oldIntersect;        
        intersect->data = oldColVal;        
        colMid->data = oldIntersect;        
    }
}