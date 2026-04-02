#include "../include/Logger.hpp"
#include <fstream>
#include <iostream>
#include <chrono>
#include <ctime>

void Logger::log(const std::string& message)   
{
    std::ofstream file("simulator.log", std::ios::app);    
 
    auto now = std::chrono::system_clock::now();    
    std::time_t nowTime = std::chrono::system_clock::to_time_t(now);   

    file << std::ctime(&nowTime) << " : " << message << std::endl;      

    file.close();   
}