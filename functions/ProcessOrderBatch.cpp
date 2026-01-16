#include "classes.hpp"
#include "functions.hpp"
#include <cstdio>
#include <map>
#include <string>
#include <queue>

void ProcessOrderBatch(std::queue<order>& Orderque, orderbook& book)
{
    while(!Orderque.empty()){
        order front = Orderque.front();
        book.executeOrder(front);
        Orderque.pop();
    }
}