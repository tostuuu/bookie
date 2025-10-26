#include "functions.hpp"
#include <iostream>
#include <random>

unsigned int randomint(unsigned long min = 0, unsigned long max = 1000)
{

    static std::random_device random;        // Random seed - creates a DIFFERENT random number every time program runs
    static std::mt19937 generator(random()); // random number engine - creatres callable object that creates a different random number each time program runs
    std::uniform_int_distribution<unsigned int> randomrange(min, max);
    unsigned int random_number = randomrange(generator);
    return random_number;
}
