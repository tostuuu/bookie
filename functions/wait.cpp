#include "functions.hpp"
#include <thread>
#include <chrono>

void wait(int mseconds)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(mseconds));
}
