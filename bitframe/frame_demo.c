

#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint8_t msg[4];
    msg[0] = 0xAA;                     // Start marker (170)
    msg[1] = 0x01;                     // Command: PING (1)
    msg[2] = 0x2A;                     // Value: 42
    msg[3] = msg[0] ^ msg[1] ^ msg[2]; // Check number (XOR fingerprint)

    printf("Clean check number: %u\n", msg[3]);

   
 // Pretend noise changed the value from 42 (0x2A) to 43 (0x2B)

 msg[1] = 0x00;
   msg[2] = 0x2B;
    uint8_t expected = msg[0] ^ msg[1] ^ msg[2];

    if (msg[3] != expected) {
        printf("Error caught! Received %u, expected %u\n", msg[3], expected);
    } else {
        printf("Message OK!\n");
    }
    return 0;
}
