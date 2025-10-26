#include "classes.hpp"
#include <iostream>
#include "functions.hpp"
#include <string>
#include <cstdio>
#include <queue>
#include <map>
#include <vector>

void createOrderBatch(int batchsize, std::queue<order>& Orderqueue)
{
    for (int i = 0;i < batchsize;i++){
        order orderin;
        orderin.printOrder();
        Orderqueue.push(orderin);
    }
}
