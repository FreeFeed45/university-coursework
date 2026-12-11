//@description not much to say here, we create menu first and work its constructor, we got do while so we can print the screen at least once and it continues until user gives a command that we didnt mention anywhere, when the do while ends everything gets sorted and gets written to file again due to destructor after the return 0

#include <iostream>
#include <fstream>
#include "Menu.hpp"
#include <sstream>

int main() {
    Menu menu;
    do{
    menu.print();
    }while(menu.askUserandGetDone());
    menu.sortMatrixesByAverage();
    return 0;   
}
