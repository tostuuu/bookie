
#ifndef CLASSES_HEADER
#define CLASSES_HEADER
#include <string>
#include <map>
#include <vector>



class order{
    public:
        enum side
        {
            BUY,
            SELL
        };
        side order_side;
        int order_size;
        long double price;
        std::string ID;
        std::string timestamp;
        enum type{
            MARKET,
            LIMIT
        };
        type order_type;
        bool is_filled;
        bool cancelled;
        void printOrder();
        bool partFilled;
        //old - This function will be used when orders are partially filled I.E : when a limit order is placed and there is only a certain % of market for that specific price level 
        //new(01/2026) - part fill is now implemented in the orderbook , part filled is now a bool used to track if a order has been part filled or not
        std::string generateID();
        order();
};
// This object class will be used for both the sell and buy side , hence the idea of using a class, that way I can define my functions once and use them for both sides
// this would also be even more useful if I where to expand the system with multiple instruments as all instruments would have their respective book
// I can then take those two orderbooks and do with them whatever I want , merge them , display them individually , separately , etc.
// An orderbook will take order class objects and dissect them in order type , price , size and side
// it will first : check LIMIT and MARKET orders and treate them separately (kind of)
// Check the existig price levels against the incoming orders regardless of its type
// I just realized I made a mistake here , market orders do not have price , they simply execute at the current price , I need to fix that ...
//[... 10 hours later ...]
// Now all market orders have a price of -1 so I could easily check order type by just checking if price is positive integer , but I have order::order_type for that

//back to the order book , a map of discrete price - volume pairs, price -> double as it can have multiple floating points and volume -> long 
class orderbook {
    public:

    std::string BookName;//the name of the book , user-assignable 
    std::map<double,long> BidBook;
    std::map<double,long> AskBook; // the actual books
    long double bestAskprice;
    int bestAskVolume;
    long double bestBidprice;
    int bestBidVolume; // I  use this to match orders
    long double lastTradePriceASK = 0;
    int lastTradeSizeASK = 0;
    long double lastTradePriceBID = 0;
    int lastTradeSizeBID = 0;
    void executeOrder(order& orderin); // take liquidity from the book 
    void addToBook(order& orderin);// adds orders to the new book
    void PrintBook(); 
    orderbook(std::string name);
};

class tape{
    public:
    std::vector<order> Order_tape; //data structure that contains all orders
    order first;
    order last;
    long int tape_size;
    void addToTape(order & orderin); // adds the order to the tape
    void PrintTape(); //prints the tape
    tape();//constructor
};


#endif