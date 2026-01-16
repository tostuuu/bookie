#include <iostream>
#include <string>
#include "functions.hpp"
#include "classes.hpp"
#include <queue>
#include <map>
#include <thread>
#include <SFML/Window.hpp>

void clearscreen(){
    std::cout << "\033c";
    std::cout.flush();
}
int main(){

    using namespace std;
    
    
    orderbook Mainbook("Main");
        //{{1, 2},{3, 4}};
        // ORDER MANAGEMENT //
    tape TAPE;
    
    //initial market liquidity injection at a prices of selling high and buying low so no trades execut, with a spread of 0.1 
    order liq_sell;
    liq_sell.order_side = order::SELL;
    liq_sell.order_size = 10000;
    liq_sell.order_type = order::LIMIT;
    liq_sell.price = 0.5;
    TAPE.addToTape(liq_sell);

    order liq_buy;
    liq_buy.order_side = order::BUY;
    liq_buy.order_size = 10000;
    liq_buy.order_type = order::LIMIT;
    liq_buy.price = 0.4;
    TAPE.addToTape(liq_buy);

    Mainbook.executeOrder(liq_sell);
    Mainbook.executeOrder(liq_buy);

    Mainbook.PrintBook();
    int orders = 100; //cleaner
    std::queue<order> queue;
    //createOrderBatch(100, queue); commented out for now
    //ProcessOrderBatch(queue, Mainbook); commented out for now 
    for (int i=0;i<orders;i++){
        //clearscreen();
        order neworder;
        TAPE.addToTape(neworder);
        neworder.printOrder();
        Mainbook.executeOrder(neworder);
        Mainbook.PrintBook();
        wait(100);
    }
    auto now = getTime();
    TAPE.PrintTape();
    cout << "[=================== SESSIOND END : " << now << " ===================]";

        return 0;
}

// order management :
// 1- Create order --> 2- place order in queue (repeat for x orders)
// 3- Retrieve order from queue --> 4- Pass order into appropiate order book 5- Merge order with existing price level , if no matching price level, create new price level 
// 6- Match updated order book with oposing order book 7- return matched order book
// Identified 2 main functions needed , both returning std::map class objects , 1- add order to book 2- match updated book with oposing side