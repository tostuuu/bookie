#include "classes.hpp"
#include "functions.hpp"
#include <vector>
#include <iostream>
#include <string>

using namespace std;

tape::tape(){

    Order_tape = {};

}

void tape::addToTape(order &orderin){

    Order_tape.push_back(orderin);
    tape_size = Order_tape.size();
    first = Order_tape.front();
    last = Order_tape.back();
    //new orders go to the back of the tape 
}

void tape::PrintTape(){
    
    std::string now = getTime();
    cout << "[ Tape at :" << now << " ]\n";
    for(int i =0;i<tape_size;i++){
        order order_to_print = Order_tape[i]; 
        order_to_print.printOrder();
    }


}