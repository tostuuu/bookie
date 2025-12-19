// this will house all order book related things !! 

#include "functions.hpp"
#include "classes.hpp"
#include <iostream>
#include <string>
#include <map>


orderbook::orderbook(std::string name){
    
    BidBook.clear();//clear the bid side
    AskBook.clear();//clear the ask side
    BookName = name;

    
}


void orderbook::addToBook(order& orderin){
    double OrderPrice = orderin.price;
    long OrderVolume = orderin.order_size;
    order::side OrderSide = orderin.order_side;
    if (OrderSide == order::BUY)
    {
        if (OrderPrice == -1)
        {
            executeOrder(orderin);//? or &orderin in here ? 
        }
        else
        { 
            BidBook[OrderPrice] += OrderVolume;
        }
    }
    else if (OrderSide == order::SELL)
    {
        if (OrderPrice == -1)
        {
            executeOrder(orderin); 
        }
        else
        {
            AskBook[OrderPrice] += OrderVolume;
        }
    }
}
void orderbook::PrintBook(){

    std::cout << "\033c";
    std::cout.flush();
    // execute the clear screen
    std::cout << "Book: " << BookName << "\n - " << std::endl;//print book name
    if(!BidBook.empty()) {
        for (auto const& [price, volume] : BidBook){
            std::cout << "---------------------------------------------------------------- \n BID - " << "$ " << price << " - " << volume << " contracts" << "\n"
                      << std::endl;
        }
    }
    else{
        std::cout << "Bid Book is empty!\n" << std::endl;
    }
    if (!AskBook.empty())
    {
        for (auto const &[price, volume] : AskBook)
        {
            std::cout << "---------------------------------------------------------------- \n ASK - " << "$ " << price << " - " << volume << " contracts" << "\n"
                      << std::endl;
        }
    }
    else
    {
        std::cout << "Ask Book is empty!" << std::endl;
    }
}
void orderbook::executeOrder(order &orderin)
{
    // do nothing for now
}

// best BID is the HIGHEST
//best ASK is the LOWEST 