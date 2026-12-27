#include <stdio.h>
#include "bitframe.h"

int main(void) {
    uint8_t msg[4];
    size_t got;

    while ((got = fread(msg, 1, 4, stdin)) > 0) {
        if (got != 4) {
            printf("BAD_LENGTH: got %zu\n", got);
        } else if (msg[0] != 0xAA) {
            printf("BAD_SYNC: got 0x%02X\n", msg[0]);
        } else {
            uint8_t expected = crc8(msg, 3);
            if (msg[3] != expected) {
                printf("BAD_CRC: got %u, expected %u\n", msg[3], expected);
            } else {
                printf("OK\n");
            }
        }
        fflush(stdout);   // Force the reply out immediately
    }
    return 0;
}
