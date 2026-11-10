#pragma once

class Button{
public: 
    Button();
    bool getState() const;
    void press();

private:
    bool isPressed;
};
