#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void reverseText(char text[]) {
    int start = 0;
    int end = strlen(text) - 1;
    char temp;

    while (start < end) {
        temp = text[start];
        text[start] = text[end];
        text[end] = temp;
        start++;
        end--;
    }
}


char flipBits(char ch) {
    ch = ch ^ (1 << 1); // flip bit 1
    ch = ch ^ (1 << 4); // flip bit 4
    return ch;
}


void encode(char text[]) {
    reverseText(text);
	int i;
    for ( i = 0; text[i] != '\0'; i++) {
        text[i] = flipBits(text[i]);
    }

    printf("\nEncoded Message: %s\n", text);
}


void decode(char text[]) {
    int i;
	for ( i = 0; text[i] != '\0'; i++) {
        text[i] = flipBits(text[i]);
    }

    reverseText(text);

    printf("\nDecoded Message: %s\n", text);
}

int main() {
    char buffer[200];
    char input[20];
    int option;

    while (1) {
        printf("\n=== TCS Secure Messaging ===\n");
        printf("1. Encode a message\n");
        printf("2. Decode a message\n");
        printf("3. Quit\n");
        printf("Choose an option: ");

        
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        option = atoi(input); // convert to integer

        switch (option) {
            case 1:
                printf("\nType your message to encode: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = '\0';
                encode(buffer);
                break;

            case 2:
                printf("\nType your message to decode: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = '\0';
                decode(buffer);
                break;

            case 3:
                printf("\nThanks for using the tool. See you next time!\n");
                return 0;

            default:
                printf("\nOops! That wasn't a valid option. Try 1, 2, or 3.\n");
        }
    }

    return 0;
}
