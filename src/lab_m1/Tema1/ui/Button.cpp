#include "Button.h"

Button::Button()
    : isPressed(false){}

bool Button::getState() const{
    return isPressed;
}

void Button::press(){
    isPressed = true;
    
}