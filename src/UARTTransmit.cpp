#include "UARTTransmit.h"

UARTTransmit::UARTTransmit(uart_inst_t *uart, uint tx_pin, uint rx_pin)
    : uart_id(uart), tx_pin(tx_pin), rx_pin(rx_pin) {}

void UARTTransmit::begin(uint baudrate) {
    uart_init(uart_id, baudrate);
    gpio_set_function(tx_pin, GPIO_FUNC_UART);
    gpio_set_function(rx_pin, GPIO_FUNC_UART);
    uart_set_format(uart_id, 8, 1, UART_PARITY_NONE);
    uart_set_hw_flow(uart_id, false, false); // 关闭 RTS/CTS
}

void UARTTransmit::sendBinary(const uint8_t *data, size_t length) {
    uart_write_blocking(uart_id, data, length);
}

void UARTTransmit::sendString(const std::string &str) {
    uart_puts(uart_id, str.c_str());
}
