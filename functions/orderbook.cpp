// this will house all order book related things !! 

#include "functions.hpp"
#include "classes.hpp"
#include <iostream>
#include <string>
#include <map>


orderbook::orderbook(std::string name, orderbook::BookSide bookside){
    orderbookSide = bookside;
    BidBook.clear();//clear the bid side
    AskBook.clear();//clear the ask side
    BookName = name;
    BestBidPrice = 0.0000;
    BestAskPrice = 0.0000;
    
}


void orderbook::addToBook(order& orderin){
    double OrderPrice = orderin.price;
    long OrderVolume = orderin.order_size;
    orderbook::BookSide bookside;
    if (orderin.order_side == order::BUY){
        bookside = orderbook::BID;
    }else if (orderin.order_side == order::SELL){
        bookside = orderbook::ASK;
    }
    if (bookside == orderbook::BID){
        BidBook[OrderPrice] = BidBook[OrderPrice] + OrderVolume;
    }else if (bookside == orderbook::ASK){
        AskBook[OrderPrice] = AskBook[OrderPrice] + OrderVolume;
    }
}
void orderbook::PrintBook(){
 
    std::string strside = "";
    if (orderbookSide == orderbook::BID)
    {
        strside = "BID";
    }else if (orderbookSide == orderbook::ASK)
    {
        strside = "ASK";
    };
                                    // execute the clear screen
    std::cout << "Book: " << BookName << "\n - " << strside << " - " << std::endl;//print book name
    if(!BidBook.empty()){
        for (auto const& [price, volume] : BidBook){
            std::cout << "$ " << price << " - " << volume << " contracts" << std::endl;
        }
    }
    else{
        std::cout << "Book is empty!" << std::endl;
    }

}
void orderbook::executeOrder(order &orderin)
{
    // do nothing for now
}
