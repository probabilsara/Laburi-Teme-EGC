#pragma once

class Timer{
public:
    Timer();
    int getCurrent();
    
private:
    int current;
    int capacity;
};