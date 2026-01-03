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

    //std::cout << "\033c";
    //std::cout.flush();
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
    std::cout << "===========================================================================\n===========================================================================\n\n";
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
// BUY ------------------------------------------------------------------------------------------
        case order::BUY:

        long double bestAskprice;
        int bestAskVolume;
            if (!AskBook.empty())
            {
                auto AskIt = AskBook.begin();
                bestAskprice = AskIt->first;
                bestAskVolume = AskIt->second;
            }else{
                std::cout << "ASK BOOK IS EMPTY!\n";
            }
// separator BUY - types ------------------------------------------------------------------------------------------
            switch (type)
            {
            case order::MARKET:
// BUY - MARKET ------------------------------------------------------------------------------------------
                if (!AskBook.empty())
                {
                    // BUY - Market - Book is NOT empty
                    if (volume <= bestAskVolume) // for market orders i don't check the price because they will execute at whatever the best available price is
                    {
                        AskBook[bestAskprice] -= volume;
                        if (AskBook[bestAskprice] == 0)
                        {
                            AskBook.erase(bestAskprice);
                        }
                        std::cout << "ORDER FILLED - BUY " << volume << " Contracts @" << bestAskprice << "$\n";
                        orderin.is_filled = true;
                    }
                    else
                    {
                        while (!AskBook.empty() && volume > 0)
                        {
                            if (volume >= bestAskVolume)
                            {
                                volume -= bestAskVolume;
                                AskBook.erase(bestAskprice);
                                std::cout << "Part fill - ORDER FILLED - BUY " << bestAskVolume << " Contracts @" << bestAskprice << "$\n";
                                // add to tape partial fill order goes here
                                orderin.partFilled = true;
                                auto it = AskBook.begin();
                                bestAskprice = it->first;
                                bestAskVolume = it->second;
                            }
                            else
                            {
                                AskBook[bestAskprice] -= volume; // order execution
                                if (AskBook[bestAskprice] == 0)
                                {
                                    AskBook.erase(bestAskprice);
                                }
                                std::cout << "Final fill - ORDER FILLED - BUY " << volume << " Contracts @" << bestAskprice << "$\n";
                                volume = 0;
                                orderin.partFilled = true;
                                orderin.is_filled = true;
                            }
                        }
                        // here we find out how many extra contracts we have
                        // we know our order is big enoug to wipe out a level
                        // we wipe a level and tell the user about their order fill
                        // reasing best prices so the new level is the one that will be wiped 
                
                    }
            }else{
                // BUY - Market - Book IS empty
                std::cout << "ORDER: " << orderin.ID << " CANCELLED - insufficient liquidity \n";
                orderin.cancelled = true ;
            }
            break;
// BUY - LIMIT ------------------------------------------------------------------------------------------
            case order::LIMIT:
            if (!AskBook.empty())
            {
                // BUY - Limit - Book is NOT empty
                if (price >= bestAskprice){//First - we check for price - is my price smaller/equal than best price? this will mean I can execute
                    if (volume <= bestAskVolume){//Enough liquidity?
                        std::cout << "ORDER FILLED - BUY " << volume << " Contracts @" << bestAskprice << "$ \n";
                        AskBook[bestAskprice] -= volume; // order execution
                        orderin.is_filled = true;
                        if (AskBook[bestAskprice]==0){
                            AskBook.erase(bestAskprice);
                        }
                    }else
                    { 
                        // Not enough Liquidity - part fill but only as much as I can fill with the current level - fill
                        while (!AskBook.empty() && volume>0 ){
                            if (price>= bestAskprice){
                                if(volume>=bestAskVolume){
                                    volume -= bestAskVolume;
                
                                    std::cout << "Part fill - ORDER FILLED - BUY " << bestAskVolume << " Contracts @" << bestAskprice << "$ \n";
                                    AskBook.erase(bestAskprice);
                                    orderin.partFilled = true;

                                    auto it = AskBook.begin();
                                    bestAskprice = it-> first;
                                    bestAskVolume = it-> second;
                

                                }else{
                                    AskBook[bestAskprice] -= volume;
                                    if (AskBook[bestAskprice] == 0){
                                        AskBook.erase(bestAskprice);
                                    }
                                    std::cout << "Final fill - ORDER FILLED - BUY " << volume << " Contracts @" << bestAskprice << "$ \n";
                                    volume = 0;
                                    orderin.partFilled = true;
                                    orderin.is_filled = true;
                                }
                
                            }else{
                                
                                break;
                            }
                        }if(volume>0){//this block will execute if the opposite book is empty , the if is for volume remaining , or if the volume is 0 , if volume is 0 it means we executed the order, therfore we can exit the loop , this handles the other situation 
                            orderin.order_size = volume;
                            addToBook(orderin); // still a valid order, not executable now tho - my price is not optimal
                            std::cout << "ORDER PLACED - BUY " << volume << " Contracts @" << price << "$ \n";
                        }

                        
                    }
                }else{ 
                    addToBook(orderin);//still a valid order, not executable now tho - my price is not optimal
                    std::cout << "ORDER PLACED - BUY " << volume << " Contracts @" << price <<"$ \n";
                }
            }else{
                // BUY - Limit - Book IS empty
                addToBook(orderin);
                std::cout << "ORDER PLACED - BUY " << volume << " Contracts @" << price << "$ \n";
            }

            break;

        }

        break;
// SELL ------------------------------------------------------------------------------------------
        case order::SELL:
            long double bestBidprice;
            int bestBidVolume;

                if (!BidBook.empty())
            {
                auto BitIt = BidBook.rbegin();
                bestBidprice = BitIt->first;
                bestBidVolume = BitIt->second;
            }else{
                std::cout << "BID BOOK IS EMPTY!\n";
            }

// SELL - types ------------------------------------------------------------------------------------------
            switch (type)
            {
            case order::MARKET:
// MARKET ------------------------------------------------------------------------------------------
                if (!BidBook.empty())
                {
                    // SELL - Market - Book is NOT empty
                    if(volume<= bestBidVolume){//check if order can be filled
                        std::cout << "ORDER FILLED - SELL " << volume << " Contracts @" << bestAskprice << "$ \n";
                        BidBook[bestBidprice] -= volume;
                        BidBook.erase(bestBidprice);

                    }else{//SELL - market - Book is NOT empty - Volume is higher than available volume 
                        
                    }

                }else{
                    // SELL - Market - Book IS empty
                    std::cout << "ORDER: " << orderin.ID  << " CANCELLED - insufficient liquidity \n";
                    orderin.cancelled = true;
                }
                break;
// LIMIT ------------------------------------------------------------------------------------------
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