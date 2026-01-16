#include "classes.hpp"
#include <string>
#include <map>
#include <iostream>
#include <queue>
unsigned int randomint(unsigned long min, unsigned long max);

std::string enumstostring(order::side , order::type);

std::string getTime();

void createOrderBatch(int batchsize, std::queue<order>& Orderque);

void ProcessOrderBatch(std::queue<order>& Orderque, orderbook& book); //old : flag can either be "e" or "a" e for Exectue executes market orders , a for Add ignores them and only adds limit orders to the book -> generates liquidity // 01/2026 new : just execute orders all the time 

void wait(int seconds);

void printFullBook(orderbook& BidBook, orderbook& AskBook);

