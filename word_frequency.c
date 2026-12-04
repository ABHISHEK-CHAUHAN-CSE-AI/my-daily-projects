#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_LEN 50

void toLowerStr(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = (char)tolower((unsigned char)str[i]);
    }
}

int main() {
    char line[500];
    char words[MAX_WORDS][MAX_LEN];
    int count[MAX_WORDS] = {0};
    int uniqueCount = 0;

    printf("Enter a sentence: ");
    if (!fgets(line, sizeof(line), stdin)) {
        return 1;
    }

    char *token = strtok(line, " \t\n.,!?;:\"'()-");
    while (token != NULL && uniqueCount < MAX_WORDS) {
        toLowerStr(token);
        int found = -1;

        for (int i = 0; i < uniqueCount; i++) {
            if (strcmp(words[i], token) == 0) {
                found = i;
                break;
            }
        }

        if (found != -1) {
            count[found]++;
        } else {
            strncpy(words[uniqueCount], token, MAX_LEN - 1);
            words[uniqueCount][MAX_LEN - 1] = '\0';
            count[uniqueCount] = 1;
            uniqueCount++;
        }

        token = strtok(NULL, " \t\n.,!?;:\"'()-");
    }

    printf("\nWord Frequencies:\n");
    for (int i = 0; i < uniqueCount; i++) {
        printf("%-15s : %d\n", words[i], count[i]);
    }

    return 0;
}
