#include "UARTForward.h"
#include <cstdio>

UARTForward::UARTForward(UARTTransmit &uart_instance)
    : uart(uart_instance) {}

// 发送二进制状态
void UARTForward::sendBinary(const GamepadState &state) {
    uart.sendBinary(reinterpret_cast<const uint8_t*>(&state), sizeof(GamepadState));
}

// 调试用：发送字符串状态
void UARTForward::sendText(const GamepadState &state) {
    std::string buf = formatState(state);
    uart.sendString(buf);
}

// 格式化 GamepadState 为文本
std::string UARTForward::formatState(const GamepadState &state) {
    char buf[320];
    snprintf(buf, sizeof(buf),
        "BTN B1:%d B2:%d B3:%d B4:%d L1:%d L2:%d L3:%d R1:%d R2:%d R3:%d "
        "S1:%d S2:%d A1:%d A2:%d A3:%d "
        "UP:%d DOWN:%d LEFT:%d RIGHT:%d "
        "LX:%d LY:%d RX:%d RY:%d LT:%d RT:%d\n",
        (state.buttons & GAMEPAD_MASK_B1) ? 1 : 0,
        (state.buttons & GAMEPAD_MASK_B2) ? 1 : 0,
        (state.buttons & GAMEPAD_MASK_B3) ? 1 : 0,
        (state.buttons & GAMEPAD_MASK_B4) ? 1 : 0,
        (state.buttons & GAMEPAD_MASK_L1) ? 1 : 0,
        (state.buttons & GAMEPAD_MASK_L2) ? 1 : 0,
        (state.buttons & GAMEPAD_MASK_L3) ? 1 : 0,
        (state.buttons & GAMEPAD_MASK_R1) ? 1 : 0,
        (state.buttons & GAMEPAD_MASK_R2) ? 1 : 0,
        (state.buttons & GAMEPAD_MASK_R3) ? 1 : 0,
        (state.buttons & GAMEPAD_MASK_S1) ? 1 : 0,
        (state.buttons & GAMEPAD_MASK_S2) ? 1 : 0,
        (state.aux & GAMEPAD_MASK_A1) ? 1 : 0,
        (state.aux & GAMEPAD_MASK_A2) ? 1 : 0,
        (state.aux & GAMEPAD_MASK_A3) ? 1 : 0,
        (state.dpad & GAMEPAD_MASK_UP) ? 1 : 0,
        (state.dpad & GAMEPAD_MASK_DOWN) ? 1 : 0,
        (state.dpad & GAMEPAD_MASK_LEFT) ? 1 : 0,
        (state.dpad & GAMEPAD_MASK_RIGHT) ? 1 : 0,
        state.lx, state.ly, state.rx, state.ry, state.lt, state.rt
    );
    return std::string(buf);
}
