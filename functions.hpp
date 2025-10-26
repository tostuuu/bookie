#include "classes.hpp"
#include <string>
#include <map>
#include <iostream>
#include <queue>
unsigned int randomint(unsigned long min, unsigned long max);

std::string enumstostring(order::side , order::type);

std::string getTime();

void createOrderBatch(int batchsize, std::queue<order>& Orderque);

void ProcessOrderBatch(std::queue<order>& Orderque, orderbook& book);

void wait(int seconds);

void printFullBook(orderbook& BidBook, orderbook& AskBook);