#include <stdio.h>
#include "bitframe.h"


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
