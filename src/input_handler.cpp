#include "input_handler.h"

#include <unistd.h>

InputHandler::InputHandler()
{
    if (!isatty(STDIN_FILENO)) {
        return;
    }

    if (tcgetattr(STDIN_FILENO, &originalSettings) != 0) {
        return;
    }

    termios nonBlockingSettings = originalSettings;
    nonBlockingSettings.c_lflag &=
        static_cast<tcflag_t>(~(ICANON | ECHO));
    nonBlockingSettings.c_cc[VMIN] = 0;
    nonBlockingSettings.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &nonBlockingSettings) == 0) {
        terminalConfigured = true;
    }
}

InputHandler::~InputHandler()
{
    if (terminalConfigured) {
        tcsetattr(STDIN_FILENO, TCSANOW, &originalSettings);
    }
}

bool InputHandler::quitPressed()
{
    if (!terminalConfigured) {
        return false;
    }

    char input = '\0';

    while (read(STDIN_FILENO, &input, 1) > 0) {
        if (input == 'q' || input == 'Q') {
            return true;
        }
    }

    return false;
}
