#pragma once

#include <termios.h>

class InputHandler {
public:
    InputHandler();
    ~InputHandler();

    bool quitPressed();

private:
    termios originalSettings{};
    bool terminalConfigured = false;
};