#ifndef UARTTRANSMIT_H
#define UARTTRANSMIT_H

#include "pico/stdlib.h"
#include "hardware/uart.h"
#include <string>

class UARTTransmit {
public:
    UARTTransmit(uart_inst_t *uart = uart1, uint tx_pin = 4, uint rx_pin = 5);

    void begin(uint baudrate = 115200);

    void sendBinary(const uint8_t *data, size_t length);
    void sendString(const std::string &str);

private:
    uart_inst_t *uart_id;
    uint tx_pin;
    uint rx_pin;
};

#endif // UARTTRANSMIT_H
