#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>

// Function prototypes for convert.c
void oct_to_bin(const char *oct, char *out);
void oct_to_hex(const char *oct, char *out);
void hex_to_bin(const char *hex, char *out);
void to_sign_magnitude(int32_t n, char *out);
void to_ones_complement(int32_t n, char *out);
void to_twos_complement(int32_t n, char *out);

#define MAX_LINE 200
#define MAX_OUTPUT 200



int main() {

    char cwd[200];
    getcwd(cwd, sizeof(cwd));
    printf("Current working dir: %s\n", cwd);

    FILE *fp = fopen("A2_tests.txt", "r");
    if (!fp) {
        printf("Error: Could not open A2_tests.txt\n");
        return 1;
    }

    char line[MAX_LINE];
    char actual[MAX_OUTPUT];
    int total = 0, passed = 0;

    while (fgets(line, sizeof(line), fp)) {
        // Ignores comments and empty lines
        if (line[0] == '#' || line[0] == '\n') continue;

        char func[50], input1[50], input2[50], expected[100];
        input2[0] = '\0';


        int items = sscanf(line, "%49s %49s %49s %99[^\n]", func, input1, input2, expected);

        // Handle cases where input2 is missing
        char exp[100];
        if (items == 3) {
            strcpy(expected, input2);
            input2[0] = '\0';
        }


        if (strcmp(func, "oct_to_bin") == 0) {
            oct_to_bin(input1, actual);
        } else if (strcmp(func, "oct_to_hex") == 0) {
            oct_to_hex(input1, actual);
        } else if (strcmp(func, "hex_to_bin") == 0) {
            hex_to_bin(input1, actual);
        } else if (strcmp(func, "to_sign_magnitude") == 0) {
            int n = atoi(input1);
            to_sign_magnitude(n, actual);
        } else if (strcmp(func, "to_ones_complement") == 0) {
            int n = atoi(input1);
            to_ones_complement(n, actual);
        } else if (strcmp(func, "to_twos_complement") == 0) {
            int n = atoi(input1);
            to_twos_complement(n, actual);
        } else {
            printf("Unknown function: %s\n", func);
            continue;
        }

        // Compare actual output vs expected output
        total++;
        if (strcmp(actual, expected) == 0) {
            printf("Test %d: %s(%s) -> PASS\n", total, func, input1);
            passed++;
        } else {
            printf("Test %d: %s(%s) -> FAIL\n  Expected: %s\n  Got:      %s\n",
                   total, func, input1, expected, actual);
        }
    }

    printf("\nSummary: %d/%d tests passed\n", passed, total);
    fclose(fp);
    return 0;
}
