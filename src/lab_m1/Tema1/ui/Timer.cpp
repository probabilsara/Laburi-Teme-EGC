#include "Timer.h"
#include "Button.h"

Timer::Timer()
    : current(30), capacity(30){}




// if button pressed -> stop timer -> reset to maxCapacity
// if timer == 0 -> stop round and can't do anything else