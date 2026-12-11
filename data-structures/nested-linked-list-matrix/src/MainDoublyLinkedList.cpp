//@description has a function that gives random matrixes that we will need when user wants to add new matrixes, and due to its construction it reads the numbers from matrixes.txt and makes small lists then inserts those to bigger list due to insert function 


#include <iostream>
#include <fstream>
#include <sstream>
#include <random>
#include <chrono>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include "MainDoublyLinkedList.hpp"

using namespace std;

    MainNode* MainDoublyLinkedList::FindPreviousByPosition(int index) { //classical find prev by position function of nodes
    MainNode *prv = head;
    int i = 1;
    for (MainNode *itr = head; itr->next != NULL && i != index; itr = itr->next, i++) {
        prv = prv->next;
    }
    return prv;
    }   
    MatrixDoublyLinkedList* MainDoublyLinkedList::randomMatrix(){ //gives us a random matrix
        static mt19937 gen(chrono::high_resolution_clock::now().time_since_epoch().count());
        uniform_int_distribution<> randomNumber(0, 99);
        uniform_int_distribution<> RowColumnNumber(1, 10);
        MatrixDoublyLinkedList* randomedMatrix = new MatrixDoublyLinkedList();
        randomedMatrix->insert(0, RowColumnNumber(gen)); //rowcolumn number gives us random number from 1 to 10 so we dont have any crazy big matrixes, 0 is our row 1 is our column number so we set these as first thing first
        randomedMatrix->insert(1, RowColumnNumber(gen));
        randomedMatrix->insert(2, randomNumber(gen));   //0 to 99 from randomnumber, now we got our first matrix number, we can work easier with setting the first one out of the cycle
        for(int i = 1; i<(randomedMatrix->getHeadofMatrix()->data * randomedMatrix->getHeadofMatrix()->next->data); i++){
            int tmpRandom = randomNumber(gen);
            bool anythingtoAdd = true;
            for(MatrixNode* tmpMatrix = randomedMatrix->getHeadofMatrix(); tmpMatrix != NULL; tmpMatrix = tmpMatrix->next){
                if(tmpRandom == tmpMatrix->data) anythingtoAdd = false;
            }
            if(anythingtoAdd){
                randomedMatrix->insert(i+2,tmpRandom);
            }
            else{
                i = i-1;
            }
        }
        return randomedMatrix; // the for cycle basically sets every node of randomedMatrix variable a random number between 0 and 99, then we return this matrix simply
    }
    MainNode* MainDoublyLinkedList::getHead() { 
        return head; //our head was private, no longer is an issue
    }
    std::string MainDoublyLinkedList::getFilePath() const {
        return filePath;
    }
    MainDoublyLinkedList::MainDoublyLinkedList() { //basically constructor reads the file and sets it to matrixes
        head = NULL;
        ifstream file;
        const string candidates[2] = {"matrixes.txt", "bin/matrixes.txt"};
        for (int i = 0; i < 2; i++) {
            file.open(candidates[i].c_str());
            if (file.is_open()) {
                filePath = candidates[i];
                break;
            }
            file.clear();
        }
#ifdef _WIN32
        if (!file.is_open()) {
            char exePath[MAX_PATH];
            DWORD len = GetModuleFileNameA(NULL, exePath, MAX_PATH);
            if (len > 0 && len < MAX_PATH) {
                string exeDir(exePath, len);
                size_t pos = exeDir.find_last_of("\\/");
                if (pos != string::npos) {
                    string exeRelativePath = exeDir.substr(0, pos + 1) + "matrixes.txt";
                    file.open(exeRelativePath.c_str());
                    if (file.is_open()) {
                        filePath = exeRelativePath;
                    }
                }
            }
        }
#endif
    if (!file.is_open()) { // if file fails to open, throw an error
        throw "Couldn't open the file";
    }
    file.clear();
    file.seekg(0); //resets the file reader to start of the file

    int listIndex = 0;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue; //skips empty lines if somehow there is any
        MatrixDoublyLinkedList* matrixes = new MatrixDoublyLinkedList();
        stringstream ss(line);
        int value;
        int nodeIndex = 0;

        this->insert(listIndex, matrixes);

        // ss >> value cuts until spaces and stores the value, and we give that value to the linked list to form our matrix, this continues until the line is empty aka one of our matrix is formed then moves on to the next line to form the next matrix.
        while (ss >> value) {
            matrixes->insert(nodeIndex, value);
            nodeIndex++;
        }
         listIndex++;
    }
    MatrixCount = listIndex; //list index basically counts all lines so we can use it to set our matrixcount for later (thankfully it also skips empty lines and it doesnt ruin or matrixcount thanks to first line of this cylce)
    file.close();

    }
    void MainDoublyLinkedList::insert(int index,MatrixDoublyLinkedList* item) {
    if (index == 0) {
        head = new MainNode(item, head);
        if (head->next != NULL) head->next->prev = head;
    }
    else {
        MainNode *prv = FindPreviousByPosition(index);
        prv->next = new MainNode(item, prv->next, prv);
        if (prv->next->next != NULL)
            prv->next->next->prev = prv->next;
    }
}
    void MainDoublyLinkedList::sortByAverage() { //not much to say, it kinda works like deleting a node from a list, it just sorts the matrixes by their arithmetic mean
        if (head == NULL || head->next == NULL) {
            return;
        }

        MainNode* sortedHead = NULL;
        MainNode* current = head;

        while (current != NULL) {
            MainNode* nextNode = current->next;
            current->prev = NULL;
            current->next = NULL;

            double currentAvg = current->data->getAverage();

            if (sortedHead == NULL || currentAvg < sortedHead->data->getAverage()) {
                current->next = sortedHead;
                if (sortedHead != NULL) {
                    sortedHead->prev = current;
                }
                sortedHead = current;
            }
            else {
                MainNode* itr = sortedHead;
                while (itr->next != NULL && itr->next->data->getAverage() <= currentAvg) {
                    itr = itr->next;
                }
                current->next = itr->next;
                if (itr->next != NULL) {
                    itr->next->prev = current;
                }
                itr->next = current;
                current->prev = itr;
            }

            current = nextNode;
        }

        head = sortedHead;
    }
    void MainDoublyLinkedList::removeAt(int index) {
    if (head == NULL || index < 0 || index >= MatrixCount) {
        return;
    }

    MainNode* toDelete = NULL;
    if (index == 0) {
        toDelete = head;
        head = head->next;
        if (head != NULL) {
            head->prev = NULL;
        }
    }
    else {
        MainNode* prv = FindPreviousByPosition(index);
        toDelete = prv->next;
        if (toDelete != NULL) {
            prv->next = toDelete->next;
            if (toDelete->next != NULL) {
                toDelete->next->prev = prv;
            }
        }
    }

    if (toDelete != NULL) {
        delete toDelete->data;
        delete toDelete;
        MatrixCount--;
    }
}
MatrixNode* MatrixDoublyLinkedList::getNodeAt(int row, int col, int colCount) { //similar to indexAt that we saw in the class
    if (head == NULL || head->next == NULL) {
        return NULL;
    }
    MatrixNode* curr = head->next->next;
    int targetSteps = row * colCount + col;
    for (int i = 0; i < targetSteps && curr != NULL; i++) {
        curr = curr->next;
    }
    return curr;
}