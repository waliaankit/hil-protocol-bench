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
    uint8_t msg[4];
    size_t got = fread(msg, 1, 4, stdin);   // Read 4 raw bytes coming in

    if (got != 4) {
        printf("BAD_LENGTH: got %zu\n", got);
        return 0;
    
}
    if (msg[0] != 0xAA) {
        printf("BAD_SYNC: got 0x%02X\n", msg[0]);
        return 0;
    }

    uint8_t expected = crc8(msg, 3);
    if (msg[3] != expected) {
        printf("BAD_CRC: got %u, expected %u\n", msg[3], expected);
    } else {
        printf("OK\n");
    }
    return 0;
}
