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
