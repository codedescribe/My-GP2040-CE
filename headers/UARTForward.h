#ifndef UARTFORWARD_H
#define UARTFORWARD_H

#include "UARTTransmit.h"
#include "gamepad.h"
#include <string>

class UARTForward {
public:
    UARTForward(UARTTransmit &uart);

    void sendBinary(const GamepadState &state);
    void sendText(const GamepadState &state);

private:
    UARTTransmit &uart;
    std::string formatState(const GamepadState &state);
};

#endif // UARTFORWARD_H
