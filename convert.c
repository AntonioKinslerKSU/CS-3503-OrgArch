//
//Antonio Kinsler.
//
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>



// Octal to Binary conversion
void oct_to_bin(const char *oct, char *out) {
    int pos = 0;
    for (int i = 0; oct[i] != '\0'; i++) {
        int digit = oct[i] - '0';  // convert char '0'-'7' to int
        out[pos++] = (digit & 4) ? '1' : '0';
        out[pos++] = (digit & 2) ? '1' : '0';
        out[pos++] = (digit & 1) ? '1' : '0';
    }
    out[pos] = '\0';
}

// Hex to Binary conversion
void hex_to_bin(const char *hex, char *out) {
    int pos = 0;
    for (int i = 0; hex[i] != '\0'; i++) {
        char c = hex[i];
        int value;
        if (c >= '0' && c <= '9') value = c - '0';
        else if (c >= 'A' && c <= 'F') value = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f') value = c - 'a' + 10;
        else continue;

        out[pos++] = (value & 8) ? '1' : '0';
        out[pos++] = (value & 4) ? '1' : '0';
        out[pos++] = (value & 2) ? '1' : '0';
        out[pos++] = (value & 1) ? '1' : '0';
    }
    out[pos] = '\0';
}

// Octal to Hex conversion
void oct_to_hex(const char *oct, char *out) {
    char bin[100];
    oct_to_bin(oct, bin);


    int len = strlen(bin);
    int pad = (4 - (len % 4)) % 4;
    char padded[120];
    for (int i = 0; i < pad; i++) padded[i] = '0';
    strcpy(padded + pad, bin);

    // Converts every 4 bits into hex
    int pos = 0;
    for (int i = 0; padded[i] != '\0'; i += 4) {
        int value = 0;
        for (int j = 0; j < 4; j++) {
            value = value * 2 + (padded[i + j] - '0');
        }
        if (value < 10) out[pos++] = '0' + value;
        else out[pos++] = 'A' + (value - 10);
    }
    out[pos] = '\0';
}

//Binary converter for signed
static void to_binary32(uint32_t n, char *out) {
    for (int i = 31; i >= 0; i--) {
        out[31 - i] = (n & (1u << i)) ? '1' : '0';
    }
    out[32] = '\0';
}


void to_sign_magnitude(int32_t n, char *out) {
    if (n >= 0) {
        to_binary32((uint32_t)n, out);
    } else {
        uint32_t mag = (uint32_t)(-n);
        to_binary32(mag, out);
        out[0] = '1'; // sets bit's sign
    }
}

void to_ones_complement(int32_t n, char *out) {
    if (n >= 0) {
        to_binary32((uint32_t)n, out);
    } else {
        uint32_t flipped = ~((uint32_t)(-n));
        to_binary32(flipped, out);
    }
}

void to_twos_complement(int32_t n, char *out) {
    uint32_t val = (uint32_t)n;
    to_binary32(val, out);
}
