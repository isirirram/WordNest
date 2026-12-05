#include "tree.h"

#include <stdlib.h>
#include <string.h>

TreeNode *createNode(void)
{
    return calloc(1, sizeof(TreeNode));
}

int normalize(char *s)
{
    size_t i;
    size_t length;

    if (s == NULL) {
        return 0;
    }

    length = strlen(s);

    if (length == 0 || length > MAX_LEN) {
        return 0;
    }

    for (i = 0; i < length; ++i) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = (char)(s[i] - 'A' + 'a');
        } else if (s[i] < 'a' || s[i] > 'z') {
            return 0;
        }
    }

    return 1;
}

int insertWord(TreeNode *root, const char *w)
{
    TreeNode *current;
    TreeNode *newNode;
    char copy[MAX_LEN + 1];
    size_t i;
    int index;

    if (root == NULL || w == NULL || strlen(w) > MAX_LEN) {
        return 0;
    }

    strcpy(copy, w);

    if (!normalize(copy)) {
        return 0;
    }

    current = root;

    for (i = 0; copy[i] != '\0'; ++i) {
        index = copy[i] - 'a';

        if (current->child[index] == NULL) {
            newNode = createNode();

            if (newNode == NULL) {
                return 0;
            }

            current->child[index] = newNode;
        }

        current = current->child[index];
    }

    if (current->isEnd) {
        return 0;
    }

    current->isEnd = 1;
    return 1;
}