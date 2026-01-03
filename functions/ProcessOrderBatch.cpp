#include "classes.hpp"
#include "functions.hpp"
#include <cstdio>
#include <map>
#include <string>
#include <queue>

void ProcessOrderBatch(std::queue<order>& Orderque, orderbook& book, char flag)
{

switch (flag){
    case 'e':
    while(!Orderque.empty()){
        order front = Orderque.front();
        if (front.order_type == order::MARKET){
            book.executeOrder(front);
        }else if (front.order_type == order::LIMIT){
            book.addToBook(front);
        }
        Orderque.pop();
    }
    break;

    case 'a':
    while(!Orderque.empty()){
        order front = Orderque.front();
        if (front.order_type == order::MARKET){
            //ignore it 
        }else if (front.order_type == order::LIMIT){
            book.addToBook(front);
        }
        Orderque.pop();
    }
    break;
    }
}