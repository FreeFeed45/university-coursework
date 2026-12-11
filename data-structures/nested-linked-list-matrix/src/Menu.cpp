//@description honestly this took just soo long to write, but i enjoyed, i enjoyed most when i was working with settings such as "isTheBoxNotDone", settings work like when they come to some specific line they check if the setting is true, if not they skip, and program sets the setting when a specific thing occurs like when the box just finishes, we need this so it doesnt repeat every for cycle, this basically handles everything the user sees, it has all the cout writing to console commands in it + + + plus it also gets data from the user with askUserandGetDone function, it sets a setting and due to that the user sees what he should 

#include "Menu.hpp"
#include <iostream>
#include <conio.h>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <cstdlib>

using namespace std;

    Menu::Menu(){
        Menu::selected = 0;
        Menu::nodeSearchingOff = true;
        Menu::rowSearchingOff = true;
        Menu::columnSearchingOff = true;
        Menu::selectedRow = -1;
        Menu::selectedColumn = -1;
        mainList = new MainDoublyLinkedList();
}
    string Menu::centerText(string tmpText){ //double and ram address being different would kinda result in it being unordered and look bad, i kinda tried to fix it with this and it did for me and i hope it does when ram adress's number of letters are different than mine
        if (tmpText.length() >= 18) {
            return "*" + tmpText.substr(0, 18) + "*";
        }
        int totalSpace = 18 - tmpText.length();
        int leftSpace = totalSpace / 2;
        int rightSpace = totalSpace - leftSpace;
        string centeredText = "*" + string(leftSpace, ' ')  + tmpText + string(rightSpace, ' ') + "*";
        return centeredText;
}
    void Menu::sortMatrixesByAverage(){
        if(this->mainList != NULL){
            this->mainList->sortByAverage();
        }
    }
    bool Menu::askUserandGetDone(){ //this function is sooooo smart i will give simple summary here:
        //we set every setting to true at first, AND everytime print works it looks whether or not settings are true or false, we set the settings to true or false here by what user wants, we have different if blocks cuz commands that user can use may be different after each command it basically does this, sets our settings and does a little bit checking to prevent unwanted things such as solving square matrix problem if user wants to swap row and columns of a matrix that isn't a square type
        string usersNeed;
        cin >> usersNeed;
        if(this->nodeSearchingOff){
            if(usersNeed == "w"){
                if(this->selected + 1 < (mainList->MatrixCount)) this->selected++;
            }
            else if(usersNeed == "s"){
                if(this->selected > 0) this->selected--;
            }
            else if(usersNeed == "q"){
                this->mainList->insert(selected, this->mainList->randomMatrix());
                this->mainList->MatrixCount++;
            }
            else if(usersNeed == "e"){
                this->mainList->insert(selected+1, this->mainList->randomMatrix());
                this->mainList->MatrixCount++;
            }
            else if(usersNeed == "f"){
                this->nodeSearchingOff = false;
            }
            if(usersNeed == "w" || usersNeed == "s" || usersNeed == "q" || usersNeed == "e" || usersNeed == "f"){
                return 1;
            }
            else{
                return 0;
            }
        }
        else if(!(this->nodeSearchingOff) && this->rowSearchingOff && this->columnSearchingOff){
            if(usersNeed == "1"){
                this->rowSearchingOff = false;
                this->selectedRow = 0;
            }
            else if(usersNeed == "2"){
                this->columnSearchingOff = false;
                this->selectedColumn = 0;
            }
            else if(usersNeed == "3"){
                MainNode* selectedNode = this->mainList->getHead();
                for(int i = 0; i < this->selected && selectedNode != NULL; i++){
                    selectedNode = selectedNode->next;
                }
                MatrixDoublyLinkedList* selectedMatrix = (selectedNode != NULL) ? selectedNode->data : NULL;
                int rCount = (selectedMatrix != NULL && selectedMatrix->getHeadofMatrix() != NULL) ? selectedMatrix->getHeadofMatrix()->data : 0;
                int cCount = (selectedMatrix != NULL && selectedMatrix->getHeadofMatrix() != NULL && selectedMatrix->getHeadofMatrix()->next != NULL) ? selectedMatrix->getHeadofMatrix()->next->data : 0;

                if(rCount != cCount){
                    cout << "bu matrix kare matris olmadigindan degisiklik olmaz" << endl;
                    _getch();
                }
                else{
                    int targetRow, targetCol;
                    cout << "satir: ";
                    cin >> targetRow;
                    cout << "sutun: ";
                    cin >> targetCol;

                    if(targetRow >= 1 && targetRow <= rCount && targetCol >= 1 && targetCol <= cCount){
                        selectedMatrix->swapRowAndColumn(targetRow - 1, targetCol - 1);
                    }
                    else{
                        cout << "Gecersiz satir veya sutun numarasi!" << endl;
                        _getch();
                    }
                }
            }
            else if(usersNeed == "x"){
                this->sortMatrixesByAverage();
                this->nodeSearchingOff = true;
            }
            if(usersNeed == "1" || usersNeed == "2" || usersNeed == "3" || usersNeed == "x"){
                return 1;
            }
            else{
                return 0;
            }
        }
        else if(!(this->nodeSearchingOff) && !(this->rowSearchingOff) && this->columnSearchingOff){ //if user wants to search on rows and maybe take action
            MainNode* selectedNode = this->mainList->getHead();
            for(int i = 0; i < this->selected && selectedNode != NULL; i++){
                selectedNode = selectedNode->next;
            }
            MatrixDoublyLinkedList* selectedMatrix = (selectedNode != NULL) ? selectedNode->data : NULL;
            int rowCount = (selectedMatrix != NULL && selectedMatrix->getHeadofMatrix() != NULL) ? selectedMatrix->getHeadofMatrix()->data : 0;

            if(usersNeed == "w"){
                if(this->selectedRow > 0){
                    this->selectedRow--;
                }
            }
            else if(usersNeed == "s"){
                if(this->selectedRow + 1 < rowCount){
                    this->selectedRow++;
                }
            }
            else if(usersNeed == "d"){
                if(selectedMatrix != NULL){
                    if(rowCount > 1){
                        selectedMatrix->deleteRow(this->selectedRow);
                        int newRowCount = selectedMatrix->getHeadofMatrix()->data;
                        if(this->selectedRow >= newRowCount){
                            this->selectedRow = newRowCount - 1;
                        }
                    }
                    else if(rowCount == 1){
                        this->mainList->removeAt(this->selected);
                        if(this->selected >= this->mainList->MatrixCount && this->selected > 0){
                            this->selected--;
                        }
                        this->rowSearchingOff = true;
                        this->nodeSearchingOff = true;
                        this->selectedRow = -1;
                    }
                }
            }
            else if(usersNeed == "x"){
                this->rowSearchingOff = true;
                this->selectedRow = -1;
            }

            if(usersNeed == "w" || usersNeed == "s" || usersNeed == "d" || usersNeed == "x"){
                return 1;
            }
            else{
                return 0;
            }
        }
        else if(!(this->nodeSearchingOff) && !(this->columnSearchingOff) && this->rowSearchingOff){
            MainNode* selectedNode = this->mainList->getHead();
            for(int i = 0; i < this->selected && selectedNode != NULL; i++){
                selectedNode = selectedNode->next;
            }
            MatrixDoublyLinkedList* selectedMatrix = (selectedNode != NULL) ? selectedNode->data : NULL;
            int colCount = (selectedMatrix != NULL && selectedMatrix->getHeadofMatrix() != NULL && selectedMatrix->getHeadofMatrix()->next != NULL) ? selectedMatrix->getHeadofMatrix()->next->data : 0;

            if(usersNeed == "a"){
                if(this->selectedColumn > 0){
                    this->selectedColumn--;
                }
            }
            else if(usersNeed == "d"){
                if(this->selectedColumn + 1 < colCount){
                    this->selectedColumn++;
                }
            }
            else if(usersNeed == "f"){
                if(selectedMatrix != NULL){
                    if(colCount > 1){
                        selectedMatrix->deleteColumn(this->selectedColumn);
                        int newColCount = selectedMatrix->getHeadofMatrix()->next->data;
                        if(this->selectedColumn >= newColCount){
                            this->selectedColumn = newColCount - 1;
                        }
                    }
                    else if(colCount == 1){
                        this->mainList->removeAt(this->selected);
                        if(this->selected >= this->mainList->MatrixCount && this->selected > 0){
                            this->selected--;
                        }
                        this->columnSearchingOff = true;
                        this->nodeSearchingOff = true;
                        this->selectedColumn = -1;
                    }
                }
            }
            else if(usersNeed == "x"){
                this->columnSearchingOff = true;
                this->selectedColumn = -1;
            }

            if(usersNeed == "a" || usersNeed == "d" || usersNeed == "f" || usersNeed == "x"){
                return 1;
            }
            else{
                return 0;
            }
        }
        return 0;
    }
    Menu::~Menu(){ //destructor, writes to the file when the program finishes, program finishes if user enters a command that isnt mentioned above, return 0 means this will work
        ofstream filee(mainList->getFilePath().c_str());
        if(filee.is_open()){
            for(MainNode* tmpMain = mainList->getHead(); tmpMain != NULL; tmpMain = tmpMain->next){
                for(MatrixNode* tmpMatrix = tmpMain->data->getHeadofMatrix(); tmpMatrix != NULL; tmpMatrix = tmpMatrix->next){
                        filee << tmpMatrix->data << " ";   
                }
                filee << endl;
            }
            filee.close();
        }
        delete mainList;
    }
    void Menu::printMatrixRow(int CurrentRow, int startRow, int Row, int Column, MatrixNode*& itrMatrix, bool padForBox) { //this function is a bit hard but also soooooo goooood when it comes to deleting lines rows columns everything anything, it makes everything perfect
    ostringstream text;
    bool isRowDeleteMode = (!(this->nodeSearchingOff) && !(this->rowSearchingOff) && this->columnSearchingOff);
    bool isColDeleteMode = (!(this->nodeSearchingOff) && !(this->columnSearchingOff) && this->rowSearchingOff);
    int totalMatrixLines = (isRowDeleteMode || isColDeleteMode) ? (Row + 2) : Row;
    int offset = CurrentRow - startRow;

    if (offset >= 0 && offset < totalMatrixLines) {
        if (isRowDeleteMode) {
            if (offset == this->selectedRow || offset == this->selectedRow + 2) {
                text << string(Column * 3 + 2, '*');
            }
            else if (offset == this->selectedRow + 1) {
                text << "* ";
                for (int i = 0; i < Column; i++, itrMatrix = itrMatrix->next) {
                    text << left << setw(2) << itrMatrix->data << " ";
                }
            }
            else {
                text << "  ";
                for (int i = 0; i < Column; i++, itrMatrix = itrMatrix->next) {
                    text << left << setw(2) << itrMatrix->data << " ";
                }
            }
        }
        else if (isColDeleteMode) {
            if (offset == 0 || offset == Row + 1) {
                for (int i = 0; i < Column; i++) {
                    if (i == this->selectedColumn) {
                        text << "|--|";
                    }
                    else {
                        text << "   ";
                    }
                }
            }
            else {
                for (int i = 0; i < Column; i++, itrMatrix = itrMatrix->next) {
                    if (i == this->selectedColumn) {
                        text << "|" << left << setw(2) << itrMatrix->data << "|";
                    }
                    else if (i == this->selectedColumn + 1) {
                        // Bir onceki sutunun sag '|' cizgisi bosluk yerine gectigi icin ekstra bosluk eklemiyoruz
                        text << left << setw(2) << itrMatrix->data << " ";
                    }
                    else {
                        text << left << setw(2) << itrMatrix->data << " ";
                    }
                }
            }
        }
        else {
            for (int i = 0; i < Column; i++, itrMatrix = itrMatrix->next) {
                text << left << setw(2) << itrMatrix->data << " ";
            }
        }

        if (padForBox) {
            cout << left << setw(34) << text.str();
        }
        else {
            cout << text.str();
        }
    }
    else if (padForBox) {
        cout << "                                  ";
    }
}
    void Menu::print(){ //so thats our main function that lets user to see everything, i won't really explain evrything unless told, but i absolutely loved doing settings type thing for example isTheBoxNotDone, function is really long cuz there are switch with 5 cases cuz user can see only 5 matrixes at max, but since there isnt much difference between case 0 and case 1 function is long kinda because of the copy pastes
        system("cls");
        if(this->nodeSearchingOff){
        cout << "------------------------------------------------------" << "           |---- Dugum Gezilimi Aktif -----------|" << endl << 
        "                                                                 |    w/s tuslari ile gezebilirsiniz   |" << endl <<
        "                                                                 |    q tusu ile one dugum ekle        |" << endl;
        }
        else if(!(this->nodeSearchingOff) && this->rowSearchingOff && this->columnSearchingOff){
        cout << "------------------------------------------------------" << "           |---- Dugum islemleri Aktif-----------|" << endl << 
        "                                                                 |        1 tusu ile satir silin       |" << endl <<
        "                                                                 |        2 tusu ile sutun silin       |" << endl;
        }
        else if(!(this->nodeSearchingOff) && !(this->rowSearchingOff) && this->columnSearchingOff){
        cout << "------------------------------------------------------" << "           |---- Satir Silme Aktif --------------|" << endl << 
        "                                                                 |    w/s tuslari ile gezebilirsiniz   |" << endl <<
        "                                                                 |    d tusu ile secili satir silin    |" << endl;
        }
        else if(!(this->nodeSearchingOff) && !(this->columnSearchingOff) && this->rowSearchingOff){
        cout << "------------------------------------------------------" << "           |---- Sutun Silme Aktif --------------|" << endl << 
        "                                                                 |    a/d tuslari ile gezebilirsiniz   |" << endl <<
        "                                                                 |    f tusu ile secili sutun silin    |" << endl;
        }
        bool isRowDeleteMode = (!(this->nodeSearchingOff) && !(this->rowSearchingOff) && this->columnSearchingOff);
        bool isColDeleteMode = (!(this->nodeSearchingOff) && !(this->columnSearchingOff) && this->rowSearchingOff);
        int extraRows = (isRowDeleteMode || isColDeleteMode) ? 2 : 0;

        switch(this->selected%5){    
            case 0:{
                ostringstream text;
                MainNode* itr = mainList->getHead();
                for(int i = 0; i < this->selected; i++, itr = itr->next){
                }
                MatrixNode* itrMatrix = itr->data->getHeadofMatrix()->next->next;
                int Row = itr->data->getHeadofMatrix()->data;
                int Column = itr->data->getHeadofMatrix()->next->data;
                int startRow = 3;
                bool isTheBoxNotDone = true;
                for(int CurrentRow = 3; CurrentRow<103;){
                    if(CurrentRow <= 42){
                        if(itr != NULL){
                            cout << "********************";
                            cout << ((9 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone && this->nodeSearchingOff){
                                cout << "|    e tusu ile arkaya dugum ekle     |";
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff) && this->rowSearchingOff && this->columnSearchingOff){
                                cout << "|  3 tusu ile satir sutun degistirin  |";    
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff)){
                                cout << "|    x tusu ile dugum gezimine gidin  |";  
                            }
                            CurrentRow++;

                            text << itr->data;
                            cout << endl << centerText(text.str());
                            text.str(""); text.clear();
                            cout << ((9 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone && this->nodeSearchingOff){
                                cout << "|    f tusu ile secili sutun silin    |";
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff) && this->rowSearchingOff && this->columnSearchingOff){
                                cout << "|  x tusu ile dugum dizilimine donun  |";    
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff)){
                                cout << "|-------------------------------------|";
                                isTheBoxNotDone = false;
                            }
                            CurrentRow++;

                            cout << endl << "--------------------";
                            cout << ((9 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone){
                                cout << "|-------------------------------------|";
                                isTheBoxNotDone = false;
                            }
                            CurrentRow++;

                            cout << endl << centerText(to_string(itr->data->getAverage()));
                            cout << ((9 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            cout << endl << "--------------------";
                            cout << ((9 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            if(itr->next != NULL) text << itr->next->data;
                            else text << "0x0";
                            cout << endl << centerText(text.str());
                            text.str(""); text.clear();
                            cout << ((9 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            cout << endl << "********************";
                            cout << ((9 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++; 

                            cout << endl << "                               ";
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            cout << endl;   
                            CurrentRow++;
                            itr = itr->next;
                        }
                        else{
                            cout << "                               ";
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            cout << endl;
                            CurrentRow++;
                        }
                    }
                    else if(Row + extraRows + 2 >= CurrentRow){ 
                        cout << "                               ";
                        printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                        cout << endl;
                        CurrentRow++;
                    }
                    else{
                        cout << "------------------------------------------------------";
                        break;
                    }
                }
                break;
            }
            case 1:{
                ostringstream text;
                MainNode* itr = mainList->getHead();
                for(int i = 0; i < this->selected - 1; i++, itr = itr->next){
                }
                MainNode* selectedNode = itr->next;
                MatrixNode* itrMatrix = selectedNode->data->getHeadofMatrix()->next->next;
                int Row = selectedNode->data->getHeadofMatrix()->data;
                int Column = selectedNode->data->getHeadofMatrix()->next->data;
                int startRow = 11;
                bool isTheBoxNotDone = true;
                for(int CurrentRow = 3; CurrentRow<103;){
                    if(CurrentRow <= 42){
                        if(itr != NULL){
                            cout << "********************";
                            cout << ((CurrentRow >= 11 && 17 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone && this->nodeSearchingOff){
                                cout << "|    e tusu ile arkaya dugum ekle     |";
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff) && this->rowSearchingOff && this->columnSearchingOff){
                                cout << "|  3 tusu ile satir sutun degistirin  |";   
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff)){
                                cout << "|    x tusu ile dugum gezimine gidin  |";  
                            }
                            CurrentRow++;

                            text << itr->data;
                            cout << endl << centerText(text.str());
                            text.str(""); text.clear();
                            cout << ((CurrentRow >= 11 && 17 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone && this->nodeSearchingOff){
                                cout << "|    f tusu ile secili sutun silin    |";
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff) && this->rowSearchingOff && this->columnSearchingOff){
                                cout << "|  x tusu ile dugum dizilimine donun  |";    
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff)){
                                cout << "|-------------------------------------|";
                                isTheBoxNotDone = false;
                            }
                            CurrentRow++;

                            cout << endl << "--------------------";
                            cout << ((CurrentRow >= 11 && 17 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone){
                                cout << "|-------------------------------------|";
                                isTheBoxNotDone = false;
                            }
                            CurrentRow++;

                            cout << endl << centerText(to_string(itr->data->getAverage()));
                            cout << ((CurrentRow >= 11 && 17 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            cout << endl << "--------------------";
                            cout << ((CurrentRow >= 11 && 17 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            if(itr->next != NULL) text << itr->next->data;
                            else text << "0x0";
                            cout << endl << centerText(text.str());
                            text.str(""); text.clear();
                            cout << ((CurrentRow >= 11 && 17 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            cout << endl << "********************";
                            cout << ((CurrentRow >= 11 && 17 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++; 

                            cout << endl << "                               ";
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            cout << endl;   
                            CurrentRow++;
                            itr = itr->next;
                        }
                        else{
                            cout << "                               ";
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            cout << endl;
                            CurrentRow++;
                        }
                    }
                    else if(Row + extraRows + 10 >= CurrentRow){ 
                        cout << "                               ";
                        printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                        cout << endl;
                        CurrentRow++;
                    }
                    else{
                        cout << "------------------------------------------------------";
                        break;
                    }
                }
                break;
            }
            case 2:{
                ostringstream text;
                MainNode* itr = mainList->getHead();
                for(int i = 0; i < this->selected - 2; i++, itr = itr->next){
                }
                MainNode* selectedNode = itr->next->next;
                MatrixNode* itrMatrix = selectedNode->data->getHeadofMatrix()->next->next;
                int Row = selectedNode->data->getHeadofMatrix()->data;
                int Column = selectedNode->data->getHeadofMatrix()->next->data;
                int startRow = 19;
                bool isTheBoxNotDone = true;
                for(int CurrentRow = 3; CurrentRow<103;){
                    if(CurrentRow <= 42){
                        if(itr != NULL){
                            cout << "********************";
                            cout << ((CurrentRow >= 19 && 25 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone && this->nodeSearchingOff){
                                cout << "|    e tusu ile arkaya dugum ekle     |";
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff) && this->rowSearchingOff && this->columnSearchingOff){
                                cout << "|  3 tusu ile satir sutun degistirin  |";    
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff)){
                                cout << "|    x tusu ile dugum gezimine gidin  |";  
                            }
                            CurrentRow++;

                            text << itr->data;
                            cout << endl << centerText(text.str());
                            text.str(""); text.clear();
                            cout << ((CurrentRow >= 19 && 25 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone && this->nodeSearchingOff){
                                cout << "|    f tusu ile secili sutun silin    |";
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff) && this->rowSearchingOff && this->columnSearchingOff){
                                cout << "|  x tusu ile dugum dizilimine donun  |";    
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff)){
                                cout << "|-------------------------------------|";
                                isTheBoxNotDone = false;
                            }
                            CurrentRow++;

                            cout << endl << "--------------------";
                            cout << ((CurrentRow >= 19 && 25 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone){
                                cout << "|-------------------------------------|";
                                isTheBoxNotDone = false;
                            }
                            CurrentRow++;

                            cout << endl << centerText(to_string(itr->data->getAverage()));
                            cout << ((CurrentRow >= 19 && 25 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            cout << endl << "--------------------";
                            cout << ((CurrentRow >= 19 && 25 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            if(itr->next != NULL) text << itr->next->data;
                            else text << "0x0";
                            cout << endl << centerText(text.str());
                            text.str(""); text.clear();
                            cout << ((CurrentRow >= 19 && 25 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            cout << endl << "********************";
                            cout << ((CurrentRow >= 19 && 25 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++; 

                            cout << endl << "                               ";
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            cout << endl;   
                            CurrentRow++;
                            itr = itr->next;
                        }
                        else{
                            cout << "                               ";
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            cout << endl;
                            CurrentRow++;
                        }
                    }
                    else if(Row + extraRows + 18 >= CurrentRow){ 
                        cout << "                               ";
                        printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                        cout << endl;
                        CurrentRow++;
                    }
                    else{
                        cout << "------------------------------------------------------";
                        break;
                    }
                }
                break;
            }
            case 3:{
                ostringstream text;
                MainNode* itr = mainList->getHead();
                for(int i = 0; i < this->selected - 3; i++, itr = itr->next){
                }
                MainNode* selectedNode = itr->next->next->next;
                MatrixNode* itrMatrix = selectedNode->data->getHeadofMatrix()->next->next;
                int Row = selectedNode->data->getHeadofMatrix()->data;
                int Column = selectedNode->data->getHeadofMatrix()->next->data;
                int startRow = 27;
                bool isTheBoxNotDone = true;
                for(int CurrentRow = 3; CurrentRow<103;){
                    if(CurrentRow <= 42){
                        if(itr != NULL){
                            cout << "********************";
                            cout << ((CurrentRow >= 27 && 33 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone && this->nodeSearchingOff){
                                cout << "|    e tusu ile arkaya dugum ekle     |";
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff) && this->rowSearchingOff && this->columnSearchingOff){
                                cout << "|  3 tusu ile satir sutun degistirin  |";  
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff)){
                                cout << "|    x tusu ile dugum gezimine gidin  |";  
                            }
                            CurrentRow++;

                            text << itr->data;
                            cout << endl << centerText(text.str());
                            text.str(""); text.clear();
                            cout << ((CurrentRow >= 27 && 33 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone && this->nodeSearchingOff){
                                cout << "|    f tusu ile secili sutun silin    |";
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff) && this->rowSearchingOff && this->columnSearchingOff){
                                cout << "|  x tusu ile dugum dizilimine donun  |";    
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff)){
                                cout << "|-------------------------------------|";
                                isTheBoxNotDone = false;
                            }
                            CurrentRow++;

                            cout << endl << "--------------------";
                            cout << ((CurrentRow >= 27 && 33 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone){
                                cout << "|-------------------------------------|";
                                isTheBoxNotDone = false;
                            }
                            CurrentRow++;

                            cout << endl << centerText(to_string(itr->data->getAverage()));
                            cout << ((CurrentRow >= 27 && 33 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            cout << endl << "--------------------";
                            cout << ((CurrentRow >= 27 && 33 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            if(itr->next != NULL) text << itr->next->data;
                            else text << "0x0";
                            cout << endl << centerText(text.str());
                            text.str(""); text.clear();
                            cout << ((CurrentRow >= 27 && 33 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            cout << endl << "********************";
                            cout << ((CurrentRow >= 27 && 33 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++; 

                            cout << endl << "                               ";
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            cout << endl;   
                            CurrentRow++;
                            itr = itr->next;
                        }
                        else{
                            cout << "                               ";
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            cout << endl;
                            CurrentRow++;
                        }
                    }
                    else if(Row + extraRows + 26 >= CurrentRow){ 
                        cout << "                               ";
                        printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                        cout << endl;
                        CurrentRow++;
                    }
                    else{
                        cout << "------------------------------------------------------";
                        break;
                    }
                }
                break;
            }
            case 4:{
                ostringstream text;
                MainNode* itr = mainList->getHead();
                for(int i = 0; i < this->selected - 4; i++, itr = itr->next){
                }
                MainNode* selectedNode = itr->next->next->next->next;
                MatrixNode* itrMatrix = selectedNode->data->getHeadofMatrix()->next->next;
                int Row = selectedNode->data->getHeadofMatrix()->data;
                int Column = selectedNode->data->getHeadofMatrix()->next->data;
                int startRow = 35;
                bool isTheBoxNotDone = true;
                for(int CurrentRow = 3; CurrentRow<103;){
                    if(CurrentRow <= 42){
                        if(itr != NULL){
                            cout << "********************";
                            cout << ((CurrentRow >= 35 && 41 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone && this->nodeSearchingOff){
                                cout << "|    e tusu ile arkaya dugum ekle     |";
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff) && this->rowSearchingOff && this->columnSearchingOff){
                                cout << "|  3 tusu ile satir sutun degistirin  |";    
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff)){
                                cout << "|    x tusu ile dugum gezimine gidin  |";  
                            }
                            CurrentRow++;

                            text << itr->data;
                            cout << endl << centerText(text.str());
                            text.str(""); text.clear();
                            cout << ((CurrentRow >= 35 && 41 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone && this->nodeSearchingOff){
                                cout << "|    f tusu ile secili sutun silin    |";
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff) && this->rowSearchingOff && this->columnSearchingOff){
                                cout << "|  x tusu ile dugum dizilimine donun  |";    
                            }
                            else if(isTheBoxNotDone && !(this->nodeSearchingOff)){
                                cout << "|-------------------------------------|";
                                isTheBoxNotDone = false;
                            }
                            CurrentRow++;

                            cout << endl << "--------------------";
                            cout << ((CurrentRow >= 35 && 41 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, isTheBoxNotDone);
                            if(isTheBoxNotDone){
                                cout << "|-------------------------------------|";
                                isTheBoxNotDone = false;
                            }
                            CurrentRow++;

                            cout << endl << centerText(to_string(itr->data->getAverage()));
                            cout << ((CurrentRow >= 35 && 41 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            cout << endl << "--------------------";
                            cout << ((CurrentRow >= 35 && 41 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            if(itr->next != NULL) text << itr->next->data;
                            else text << "0x0";
                            cout << endl << centerText(text.str());
                            text.str(""); text.clear();
                            cout << ((CurrentRow >= 35 && 41 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++;

                            cout << endl << "********************";
                            cout << ((CurrentRow >= 35 && 41 >= CurrentRow) ? "  <-       " : "           ");
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            CurrentRow++; 

                            cout << endl << "                               ";
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            cout << endl;   
                            CurrentRow++;
                            itr = itr->next;
                        }
                        else{
                            cout << "                               ";
                            printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                            cout << endl;
                            CurrentRow++;
                        }
                    }
                    else if(Row + extraRows + 34 >= CurrentRow){ 
                        cout << "                               ";
                        printMatrixRow(CurrentRow, startRow, Row, Column, itrMatrix, false);
                        cout << endl;
                        CurrentRow++;
                    }
                    else{
                        cout << "------------------------------------------------------";
                        break;
                    }
                }
                break;
            }
        }
        cout << endl <<
        "Not: Bahsedilenler harici bir komut ile birlikte dosyanizi guncelleyebilir ve programi sonlandirabilirsiniz." << endl <<
        "Komut: ";
    }


