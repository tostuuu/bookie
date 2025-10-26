#include <iostream>
#include <string>
#include "functions.hpp"
#include "classes.hpp"
#include <queue>
#include <map>
#include <thread>
int main(){

    using namespace std;
    orderbook book1("ASK book",orderbook::BookSide::ASK);
    orderbook book2("BID book", orderbook::BookSide::BID);
    std::queue<order> Orderque;
    std::queue<order> Orderque2;

    //{{1, 2},{3, 4}};
    // ORDER MANAGEMENT //
    for(int i = 0; i < 100; i++){
        createOrderBatch(10, Orderque);
        order example;
        printOrder(example);
        ProcessOrderBatch(Orderque, book1);
        createOrderBatch(10, Orderque2);
        ProcessOrderBatch(Orderque2, book2);
        printFullBook(book1, book2);
        wait(randomint(100, 300));
        
    }

    return 0;
}

// order management :
// 1- Create order --> 2- place order in queue (repeat for x orders)
// 3- Retrieve order from queue --> 4- Pass order into appropiate order book 5- Merge order with existing price level , if no matching price level, create new price level 
// 6- Match updated order book with oposing order book 7- return matched order book
// Identified 2 main functions needed , both returning std::map class objects , 1- add order to book 2- match updated book with oposing side