#include "tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* read a line and remove the newline, returns 0 if no input */
int read_input(char *s) {
    int len;
    if (fgets(s, 200, stdin) == NULL) {
        return 0;
    }
    len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
    return 1;
}

/* ask for a word, returns 1 if it is ok */
int get_word(char *msg, char *word) {
    printf("%s", msg);
    read_input(word);
    if (strlen(word) == 0) {
        printf("Empty input\n");
        return 0;
    }
    if (strlen(word) >= MAX_LEN || normalize(word) == 0) {
        printf("Invalid word\n");
        return 0;
    }
    return 1;
}

int main() {
    TreeNode *root;
    char line[200], word[200];

    root = createNode();

    while (1) {
        printf("\n1. Insert\n2. Search\n3. Check prefix\n");
        printf("4. Show words with prefix\n5. Suggestions\n6. Count\n");
        printf("7. Display all\n8. Delete\n0. Exit\n");
        printf("Enter choice: ");

        if (read_input(line) == 0) {
            freeTree(root);
            return 0;
        }
        if (strlen(line) != 1) {
            printf("Invalid choice\n");
            continue;
        }

        switch (line[0]) {
        case '1':
            if (get_word("Enter word: ", word)) {
                if (searchWord(root, word))
                    printf("Word already exists\n");
                else if (insertWord(root, word))
                    printf("%s is inserted\n", word);
            }
            break;
        case '2':
            if (get_word("Enter word: ", word)) {
                if (searchWord(root, word))
                    printf("%s is found\n", word);
                else
                    printf("%s is not found\n", word);
            }
            break;
        case '3':
            if (get_word("Enter prefix: ", word)) {
                if (prefixExists(root, word))
                    printf("Prefix exists\n");
                else
                    printf("Prefix does not exist\n");
            }
            break;
        case '4':
            if (get_word("Enter prefix: ", word))
                printWithPrefix(root, word);
            break;
        case '5':
            if (get_word("Enter prefix: ", word))
                suggestWords(root, word, 5);
            break;
        case '6':
            printf("Total words = %d\n", countWords(root));
            break;
        case '7':
            displayAll(root);
            break;
        case '8':
            if (get_word("Enter word: ", word)) {
                if (deleteWord(root, word))
                    printf("%s is deleted\n", word);
                else
                    printf("%s is not found\n", word);
            }
            break;
        case '0':
            freeTree(root);
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}