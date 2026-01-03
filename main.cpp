#include <iostream>
#include <string>
#include "functions.hpp"
#include "classes.hpp"
#include <queue>
#include <map>
#include <thread>

void clearscreen(){
    std::cout << "\033c";
    std::cout.flush();
}
int main(){

    using namespace std;
 
    std::queue<order> Orderque;
    std::queue<order> Orderque2;
    orderbook Mainbook("Main");
        //{{1, 2},{3, 4}};
        // ORDER MANAGEMENT //
    std::queue<order> queue;
    createOrderBatch(100, queue);
    ProcessOrderBatch(queue, Mainbook, 'a');
    Mainbook.PrintBook();
    int orders = 30; //cleaner
    for (int i=0;i<orders;i++){
        order neworder;
        neworder.order_side = order::BUY;
        neworder.printOrder();
        Mainbook.executeOrder(neworder);
        Mainbook.PrintBook();
        wait(100);
    }

    return 0;
}

// order management :
// 1- Create order --> 2- place order in queue (repeat for x orders)
// 3- Retrieve order from queue --> 4- Pass order into appropiate order book 5- Merge order with existing price level , if no matching price level, create new price level 
// 6- Match updated order book with oposing order book 7- return matched order book
// Identified 2 main functions needed , both returning std::map class objects , 1- add order to book 2- match updated book with oposing side