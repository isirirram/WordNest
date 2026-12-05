#include "tree.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 1 if the node has at least one child, else 0 */
static int hasChildren(TreeNode *node)
{
    int i;

    for (i = 0; i < ALPHA; ++i) {
        if (node->child[i] != NULL) {
            return 1;
        }
    }
    return 0;
}

/* Recursive helper. Sets *deleted = 1 if the word was found.
   Returns 1 if the caller should free this node (no children, not a word end). */
static int deleteHelper(TreeNode *node, const char *w, int depth, int *deleted)
{
    int index;

    if (node == NULL) {
        return 0;
    }

    /* reached the last letter of the word */
    if (w[depth] == '\0') {
        if (!node->isEnd) {
            return 0;              /* path exists but word was never stored */
        }
        node->isEnd = 0;
        *deleted = 1;
        return !hasChildren(node); /* free only if nothing else hangs below */
    }

    index = w[depth] - 'a';

    if (deleteHelper(node->child[index], w, depth + 1, deleted)) {
        free(node->child[index]);
        node->child[index] = NULL;
        return !node->isEnd && !hasChildren(node);
    }
    return 0;
}

int deleteWord(TreeNode *root, const char *w)
{
    char copy[MAX_LEN + 1];
    int deleted = 0;
    int index;

    if (root == NULL || w == NULL || strlen(w) > MAX_LEN) {
        return 0;
    }

    strcpy(copy, w);

    if (!normalize(copy)) {
        return 0;
    }

    /* handle the first level here so the root itself is never freed */
    index = copy[0] - 'a';

    if (deleteHelper(root->child[index], copy, 1, &deleted)) {
        free(root->child[index]);
        root->child[index] = NULL;
    }
    return deleted;
}

int countWords(TreeNode *root)
{
    int i;
    int count;

    if (root == NULL) {
        return 0;
    }

    count = root->isEnd ? 1 : 0;

    for (i = 0; i < ALPHA; ++i) {
        count += countWords(root->child[i]);
    }
    return count;
}

/* DFS a to z, building the word in buf */
static void displayHelper(TreeNode *node, char *buf, int len, int *num)
{
    int i;

    if (node->isEnd) {
        buf[len] = '\0';
        printf("  %d. %s\n", ++(*num), buf);
    }

    for (i = 0; i < ALPHA; ++i) {
        if (node->child[i] != NULL && len < MAX_LEN) {
            buf[len] = (char)('a' + i);
            displayHelper(node->child[i], buf, len + 1, num);
        }
    }
}

void displayAll(TreeNode *root)
{
    char buf[MAX_LEN + 1];
    int num = 0;

    if (root == NULL) {
        printf("  Dictionary is empty.\n");
        return;
    }

    printf("All words in the dictionary:\n");
    displayHelper(root, buf, 0, &num);

    if (num == 0) {
        printf("  Dictionary is empty.\n");
    }
}

void freeTree(TreeNode *root)
{
    int i;

    if (root == NULL) {
        return;
    }

    for (i = 0; i < ALPHA; ++i) {
        freeTree(root->child[i]);
    }
    free(root);
}