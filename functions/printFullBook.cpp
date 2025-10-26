#include "functions.hpp"
#include "classes.hpp"
#include <iostream>
// since te bid side and the ask side are orderbook class objects , with their respective printbook functions , I need a specific function to pring both sudes at once
void printFullBook(orderbook & BidBook, orderbook & AskBook){
    //std::cout << "\033c" << std::endl;             // clear screen
    //std::cout.flush();
    
    BidBook.PrintBook();
    AskBook.PrintBook();
}
