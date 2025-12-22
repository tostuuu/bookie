#include "classes.hpp"
#include <iostream>
#include "functions.hpp"
#include <random>
#include <string>
#include <ctime>
#include <cstdio>

std::string enumstostring(order::side side, order::type type){
    std::string strside;
    std::string strtype;
    if (side == order::BUY)
    {
        strside = "BUY";
    }
    else if (side == order::SELL)
    {
        strside = "SELL";
    }
    if (type == order::MARKET)
    {
        strtype = "MARKET";
    }
    else if (type == order::LIMIT)
    {
        strtype = "LIMIT";
    }
    return " " + strtype + " - " + strside + " ";
}

std::string order::generateID(){
    char buffer[9];
    unsigned int integerid = randomint(0, 4294967295);
    snprintf(buffer, sizeof(buffer), "%X", integerid);
    std::string id = buffer;
    return id;
}

        order::order(){
            order_side = order::side(randomint(0, 1)); // actually randm order side
            order_type = order::type(randomint(0, 1));
            order_size = randomint(1, 1000);
            if (order_type == order::MARKET)
            {
                price = -1;
        }else{
            price = randomint(1, 10) / 10.0;
        }
       // since WE ASSUME  that  orders cannot have negative prices , I will use the number -1 as a placeholder to signify "current market price" or "best available price" so the cheapest ASK and the most expensive BID
       // in this case we could prevent the system from breaking , if we where to allow users to place orders in this system , to only allow positive values to be writen in the input price field 
        ID = generateID();
        timestamp = getTime();
        is_filled = false;
        cancelled = false;
    }
void order::printOrder(){
    std::cout <<"Order ID: " << ID << ", " << "Price: " << price << ", " << "Order Size: " << order_size << ", " << enumstostring(order_side, order_type) << ", " << "time: " << timestamp << "\n"<< std::endl;
}


void order::partFilled(){

}

