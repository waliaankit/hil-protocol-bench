#include <stdio.h>
#include "bitframe.h"

int main(void) {
    uint8_t msg[4];
    int ch;

    while ((ch = fgetc(stdin)) != EOF) {
        if ((uint8_t)ch != 0xAA) {
            continue;  // Throw away junk bytes until we spot 0xAA
        }

        msg[0] = 0xAA;
        size_t rest = fread(&msg[1], 1, 3, stdin);
        if (rest != 3) {
            printf("BAD_LENGTH: got %zu\n", rest + 1);
            fflush(stdout);
            break;
        }

        uint8_t expected = crc8(msg, 3);
        if (msg[3] != expected) {
            printf("BAD_CRC: got %u, expected %u\n", msg[3], expected);
        } else {
            printf("OK\n");
        }
        fflush(stdout);
    }
    return 0;
}
