     /*
 * Author: Aidan Fernandes
 * Clemson Login Name: Aferna6
 * Course Number: ECE 2220
 * Semester: Spring 2025
 * Assignment Number: Lab 3 – Bitwise Ops – Error Control Coding
 *
 * Purpose:
 * This program implements a (21,16) Hamming code encoder and decoder. It encodes two 
 * ASCII characters into a 21-bit codeword by inserting parity bits, and decodes a 6-digit 
 * hexadecimal codeword back into the original 16-bit information word. The program uses 
 * bitwise operators to manipulate the bits without using arrays to store individual bits.
 *
 * Assumptions:
 * - The program assumes that the user will provide valid commands and input formats as prompted.
 * - For encoding, the input should consist of exactly two printable ASCII characters.
 * - For decoding, the input should be a valid 6-digit hexadecimal number.
 * - The program performs basic validation but does not handle extensive error checking.
 *
 * Known Bugs:
 * - The program has minimal error handling; invalid input formats may lead to unexpected behavior.
 * - It does not handle errors beyond the single-bit error correction capability of the Hamming code.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Function Prototypes */
unsigned int encode(unsigned short info);
unsigned short decode(unsigned int code);
void print_binary(unsigned int value, int bits);

/*
 *  Function: main
 *  ----------------------------
 *  Entry point of the program.
 *  Prompts the user for a command ("encode", "decode", or "exit") and processes it.
 *
 *  Returns: 0 on successful execution.
 */
int main(void) {
    /* Print the introduction and instructions for the program */
    printf("Welcome to the Error Control Coding Program (p3.c)\n");
    printf("This program encodes two ASCII characters into a (21,16) Hamming code and decodes a 6-digit hexadecimal codeword.\n");
    printf("\nCommands:\n");
    printf("  encode <char1> <char2>   : Encode two ASCII characters\n");
    printf("  decode <6-hex-digits>    : Decode a 6-digit hexadecimal codeword\n");
    printf("  exit                     : Exit the program\n");

    char input[100];  // Buffer for user input

    /* Main loop: continue until the user enters the exit command */
    while (1) {
        printf("\nEnter command: ");
        if (!fgets(input, sizeof(input), stdin)) {
            /* If an error or EOF is encountered, exit the loop */
            break;
        }

        /* Remove the newline character from input */
        input[strcspn(input, "\n")] = '\0';

        /* Tokenize the input by spaces to separate the command and its arguments */
        char *command = strtok(input, " ");
        if (command == NULL) {
            continue; // Empty input; prompt again.
        }

        /* Check for the exit command */
        if (strcmp(command, "exit") == 0) {
            printf("Exiting program.\n");
            break;
        }
        /* Process the "encode" command */
        else if (strcmp(command, "encode") == 0) {
            /* Expect two ASCII characters as arguments */
            char *char1_str = strtok(NULL, " ");
            char *char2_str = strtok(NULL, " ");
            if (char1_str == NULL || char2_str == NULL) {
                printf("Error: encode command requires two characters.\n");
                continue;
            }
            /* Use only the first character of each input token */
            char char1 = char1_str[0];
            char char2 = char2_str[0];

            /*
             * Construct the 16-bit information word.
             * The first entered character is stored in the lower 8 bits,
             * and the second character is stored in the upper 8 bits.
             */
            unsigned short info = (((unsigned short)char2) << 8) | ((unsigned short)char1);

            /* Display the information word */
            printf("\nEncoding characters: '%c' and '%c'\n", char1, char2);
            printf("Information word (hex): 0x%04X\n", info);
            printf("Information word (binary): ");
            print_binary(info, 16);
            printf("\n");

            /*
             * Encode the 16-bit information word into a 21-bit codeword.
             * The function 'encode' will insert the information bits into positions
             * that are not parity bits and then calculate and set the parity bits.
             */
            unsigned int code = encode(info);

            /* Retrieve and print each parity bit from the codeword */
            int p1   = (code >> (1 - 1)) & 1;
            int p2   = (code >> (2 - 1)) & 1;
            int p4   = (code >> (4 - 1)) & 1;
            int p8   = (code >> (8 - 1)) & 1;
            int p16  = (code >> (16 - 1)) & 1;
            printf("\nParity bits:\n");
            printf("  P1 (bit 1): %d\n", p1);
            printf("  P2 (bit 2): %d\n", p2);
            printf("  P4 (bit 4): %d\n", p4);
            printf("  P8 (bit 8): %d\n", p8);
            printf("  P16 (bit 16): %d\n", p16);

            /* Display the final codeword in both hexadecimal and binary formats */
            printf("\nEncoded codeword (hex): 0x%06X\n", code);
            printf("Encoded codeword (binary): ");
            /* The codeword is 21 bits, but we print it in a 24-bit field.
             * The upper 3 bits are unused and represented as dashes.
             */
            printf("---");  // Representing the 3 unused bits
            print_binary(code, 21);
            printf("\n");
        }
        /* Process the "decode" command */
        else if (strcmp(command, "decode") == 0) {
            /* Expect a 6-digit hexadecimal codeword as the argument */
            char *hexStr = strtok(NULL, " ");
            if (hexStr == NULL || strlen(hexStr) != 6) {
                printf("Error: decode command requires a 6-digit hexadecimal codeword.\n");
                continue;
            }
            unsigned int code;
            if (sscanf(hexStr, "%x", &code) != 1) {
                printf("Error: Invalid hexadecimal input.\n");
                continue;
            }

            /* Display the entered hex codeword */
            printf("\nDecoding codeword: %s\n", hexStr);
            printf("Hex digits: ");
            for (int i = 0; i < 6; i++) {
                printf("%c ", hexStr[i]);
            }
            printf("\n");

            /* Print the binary representation:
             * Print 3 dashes for the unused upper bits, then the 21-bit codeword.
             */
            printf("Binary representation: ");
            printf("---");
            print_binary(code, 21);
            printf("\n");

            /* For debugging and clarity, print carets (^) under the information bits.
             * Information bits are located in codeword positions that are NOT 1,2,4,8,16.
             * We print 3 spaces for the 3 unused bits before processing the 21-bit codeword.
             */
            printf("                     ");
            for (int pos = 21; pos >= 1; pos--) {
                if (pos == 1 || pos == 2 || pos == 4 || pos == 8 || pos == 16)
                    printf("  ");  // Skip parity bit positions
                else
                    printf("^ ");
            }
            printf("\n");

            /*
             * Extract the 16-bit information word from the 21-bit codeword.
             * The function 'decode' iterates through the codeword and collects bits
             * from positions that are not parity bits.
             */
            unsigned short info = decode(code);

            /* Display the extracted information word in binary (grouped in nibbles) */
            printf("Extracted information word (binary): ");
            print_binary(info, 16);
            printf("\n");

            /* Display the extracted information word in hexadecimal, splitting into two bytes */
            printf("Extracted information word (hex): %02X %02X\n", (info >> 8) & 0xFF, info & 0xFF);

            /*
             * Convert the 16-bit information word back into ASCII characters.
             * According to the encoding, the high byte is the second character and the 
             * low byte is the first character.
             */
            char char_high = (char)((info >> 8) & 0xFF);
            char char_low  = (char)(info & 0xFF);
            printf("Decoded ASCII characters: '%c' '%c'\n", char_high, char_low);
        }
        /* Unknown command handling */
        else {
            printf("Unknown command. Please enter 'encode', 'decode', or 'exit'.\n");
        }
    }  // end while

    return 0;
}

/*
 * =====================================================================================
 *  Function: encode
 *  ----------------------------
 *  Encodes a 16-bit information word into a 21-bit Hamming codeword.
 *
 *  Parameters:
 *      info - The 16-bit information word to encode.
 *
 *  Returns:
 *      An unsigned int containing the 21-bit codeword in its lower 21 bits.
 *
 *  Process:
 *      1. Insert the 16 information bits into the codeword at positions that are not
 *         reserved for parity bits. The parity bits are located at positions 1, 2, 4,
 *         8, and 16 (positions are 1-indexed).
 *      2. For each parity bit, compute the parity over the positions in the codeword whose
 *         index (in binary) has the bit corresponding to that parity position set (excluding
 *         the parity bit's own position).
 *      3. Set each parity bit so that the overall parity for its group is even.
 * =====================================================================================
 */
unsigned int encode(unsigned short info) {
    unsigned int code = 0;   // Will hold the final 21-bit codeword
    int infoBitIndex = 0;    // Index to track which bit from the info word is to be inserted

    /* Insert the 16 information bits into non-parity positions of the codeword.
     * Codeword positions are numbered 1 to 21 (with bit 1 being the least significant bit).
     * Parity bit positions (1,2,4,8,16) are skipped.
     */
    for (int pos = 1; pos <= 21; pos++) {
        if (pos == 1 || pos == 2 || pos == 4 || pos == 8 || pos == 16) {
            // This position is reserved for a parity bit.
            continue;
        } else {
            // Extract the corresponding bit from the information word.
            int bit = (info >> infoBitIndex) & 1;
            if (bit) {
                /* Set the bit in the codeword.
                 * Since C uses 0-indexed bit positions, we set bit (pos-1). */
                code |= (1 << (pos - 1));
            }
            infoBitIndex++;  // Move to the next bit of the information word.
        }
    }

    /* Now calculate and insert the parity bits.
     * For each parity bit at position p (where p is 1,2,4,8,16), iterate through
     * all positions (1 to 21) that have the corresponding bit in their index set.
     * Skip the parity bit's own position when computing the parity.
     */
    int parityPositions[5] = {1, 2, 4, 8, 16};
    for (int i = 0; i < 5; i++) {
        int p = parityPositions[i];
        int parity = 0;  // Initialize parity accumulator
        for (int pos = 1; pos <= 21; pos++) {
            if (pos & p) {  // Check if position 'pos' includes the bit for parity 'p'
                if (pos == p)
                    continue;  // Do not include the parity bit itself
                if ((code >> (pos - 1)) & 1)
                    parity ^= 1;  // Toggle parity if bit is 1
            }
        }
        /* Set the parity bit in the codeword so that the total parity is even */
        if (parity) {
            code |= (1 << (p - 1));
        } else {
            code &= ~(1 << (p - 1));
        }
    }
    return code;
}

/*
 * =====================================================================================
 *  Function: decode
 *  ----------------------------
 *  Extracts the original 16-bit information word from a 21-bit Hamming codeword.
 *
 *  Parameters:
 *      code - The 21-bit codeword (stored in the lower 21 bits of an unsigned int).
 *
 *  Returns:
 *      The extracted 16-bit information word.
 *
 *  Process:
 *      1. Iterate through codeword positions 1 to 21.
 *      2. Skip the parity bit positions (1,2,4,8,16).
 *      3. For each non-parity position, extract the bit and insert it into the 
 *         information word, starting with the least significant bit.
 * =====================================================================================
 */
unsigned short decode(unsigned int code) {
    unsigned short info = 0;  // Will hold the extracted 16-bit information word
    int infoBitIndex = 0;     // Bit index for the information word

    for (int pos = 1; pos <= 21; pos++) {
        if (pos == 1 || pos == 2 || pos == 4 || pos == 8 || pos == 16) {
            // Skip parity bits.
            continue;
        } else {
            int bit = (code >> (pos - 1)) & 1;  // Extract bit from codeword.
            if (bit) {
                info |= (1 << infoBitIndex);
            }
            infoBitIndex++;  // Move to the next information bit.
        }
    }
    return info;
}

/*
 * =====================================================================================
 *  Function: print_binary
 *  ----------------------------
 *  Prints the binary representation of an unsigned integer.
 *
 *  Parameters:
 *      value - The unsigned integer to print.
 *      bits  - The number of bits to print (e.g., 16 for a 16-bit number).
 *
 *  Process:
 *      1. Loop from the most significant bit (bits-1) down to 0.
 *      2. Print '1' or '0' depending on the value of each bit.
 *      3. Insert a space after every 4 bits for readability.
 * =====================================================================================
 */
void print_binary(unsigned int value, int bits) {
    for (int i = bits - 1; i >= 0; i--) {
        printf("%d", (value >> i) & 1);
        if (i % 4 == 0 && i != 0) {
            printf(" ");
        }
    }
}
