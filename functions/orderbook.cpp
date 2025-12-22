// this will house all order book related things !! 

#include "functions.hpp"
#include "classes.hpp"
#include <iostream>
#include <string>
#include <map>


orderbook::orderbook(std::string name){
    
    BidBook.clear();//clear the bid side
    AskBook.clear();//clear the ask side
    BookName = name;

    
}


void orderbook::addToBook(order& orderin){
    double OrderPrice = orderin.price;
    long OrderVolume = orderin.order_size;
    order::side OrderSide = orderin.order_side;
    if (OrderSide == order::BUY)
    {
        if (OrderPrice == -1)
        {
            executeOrder(orderin);//? or &orderin in here ? 
        }
        else
        { 
            BidBook[OrderPrice] += OrderVolume;
        }
    }
    else if (OrderSide == order::SELL)
    {
        if (OrderPrice == -1)
        {
            executeOrder(orderin); 
        }
        else
        {
            AskBook[OrderPrice] += OrderVolume;
        }
    }
}
void orderbook::PrintBook(){

    std::cout << "\033c";
    std::cout.flush();
    // execute the clear screen
    std::cout << "Book: " << BookName << "\n - " << std::endl;//print book name
    if(!BidBook.empty()) {
        for (auto const& [price, volume] : BidBook){
            std::cout << "---------------------------------------------------------------- \n BID - " << "$ " << price << " - " << volume << " contracts" << "\n"
                      << std::endl;
        }
    }
    else{
        std::cout << "Bid Book is empty!\n" << std::endl;
    }
    if (!AskBook.empty())
    {
        for (auto const &[price, volume] : AskBook)
        {
            std::cout << "---------------------------------------------------------------- \n ASK - " << "$ " << price << " - " << volume << " contracts" << "\n"
                      << std::endl;
        }
    }
    else
    {
        std::cout << "Ask Book is empty!" << std::endl;
    }
}
void orderbook::executeOrder(order &orderin)
{
    long double price = orderin.price;
    int volume = orderin.order_size;
    enum order::type type = orderin.order_type;
    enum order::side side = orderin.order_side;
    int PartFilledVolume;
    // Now we check if the price exist in the book
    //before anything we get the best prices - the ones where orders get executed

    //leaving this here so I can refernce it when implementing
    

    

        // bestBid = BidBook.rbegin();
        //
        switch (side)
        {
        case order::BUY:

        long double bestAskprice;
        int bestAskVolume;
            if (!AskBook.empty())
            {
                auto AskIt = AskBook.begin();
                bestAskprice = AskIt->first;
                bestAskVolume = AskIt->second;
            }else{
                std::cout << "ASK BOOK IS EMPTY!";
            }
        switch (type)
        {
            case order::MARKET:

            if(!AskBook.empty())
            {
                // BUY - Market - Book is NOT empty
                if (volume <= bestAskVolume)
                {
                    AskBook[bestAskprice] -= volume;
                    if (AskBook[bestAskprice] == 0){
                        AskBook.erase(bestAskprice);
                    }
                    std::cout << "ORDER FILLED - BUY " << volume << " Contracts @" << bestAskprice << "$";
                }
            }else{
                // BUY - Market - Book IS empty
                std::cout << "ORDER CANCELLED - insufficient liquidity \n";
                
            }
            break;

            case order::LIMIT:
            if (!AskBook.empty())
            {
                // BUY - Limit - Book is NOT empty
                if (price >= bestAskprice){
                    if (volume <= bestAskVolume){
                        AskBook[bestAskprice] -= volume;
                        if (AskBook[bestAskprice]==0){
                            AskBook.erase(bestAskprice);
                        }
                    }else{//part fill implementation
                        }
                }else{
                    addToBook(orderin);//still a valid order, not executable now tho
                    std::cout << "ORDER PLACED - " << volume << " Contracts @" << price <<"$ \n";
                }
            }else{
                // BUY - Limit - Book IS empty
                addToBook(orderin);
                std::cout << "ORDER PLACED - " << volume << " Contracts @" << price << "$ \n";
            }

            break;

        }

        break;

        case order::SELL:
            long double bestBidprice;
            int bestBidVolume;

                if (!BidBook.empty())
            {
                auto BitIt = BidBook.rbegin();
                bestBidprice = BitIt->first;
                bestBidVolume = BitIt->second;
            }else{
                std::cout << "BID BOOK IS EMPTY!";
            }

            switch (type)
            {
            case order::MARKET:

                if (!BidBook.empty())
                {
                    // SELL - Market - Book is NOT empty
                }else{
                    // SELL - Market - Book IS empty
                    std::cout << "ORDER CANCELLED - insufficient liquidity \n";
                }
                break;

            case order::LIMIT:
                if (!BidBook.empty())
                {
                    // SELL - Limit - Book is NOT empty
                }else{
                    // SELL - Limit - Book IS empty
                }

                break;
            }
        break;
    }


    
}

// best BID is the HIGHEST
//best ASK is the LOWEST 
// BEST PRICES MUST BE EXHAUSTED FIRST BEFORE ORDERS CAN BE EXECUTED AT ANY OTHER PRICE