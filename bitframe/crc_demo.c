#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

uint8_t crc8(const uint8_t *data, size_t len) {
    uint8_t crc = 0x00;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++) {
            if (crc & 0x80) {
                crc = (uint8_t)((crc << 1) ^ 0x07);
            } else {
                crc = (uint8_t)(crc << 1);
            }
        }
    }
    return crc;
}

int main(void) {
    uint8_t msg[4] = {0xAA, 0x01, 0x2A, 0};
    msg[3] = crc8(msg, 3);
    printf("Clean CRC-8: %u\n", msg[3]);

    // Exact same double-byte corruption that fooled XOR:
    msg[1] = 0x00;
    msg[2] = 0x2B;
    uint8_t expected = crc8(msg, 3);

    if (msg[3] != expected) {
        printf("Error caught! Received %u, expected %u\n", msg[3], expected);
    } else {
        printf("Message OK!\n");
    }
    return 0;
}              
