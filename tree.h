#ifndef TREE_H
#define TREE_H

#define ALPHA 26
#define MAX_LEN 100

typedef struct TreeNode {
    struct TreeNode *child[ALPHA];
    int isEnd;               /* 1 = a valid word ends here */
} TreeNode;

/* Member 1: Core & Insert (core.c) */
TreeNode* createNode(void);
int  normalize(char *s);     /* 1 = valid, 0 = invalid */
int  insertWord(TreeNode *root, const char *w);

/* Member 2: Search & Suggestions (search.c) */
TreeNode* findNode(TreeNode *root, const char *p);
int  searchWord(TreeNode *root, const char *w);
int  prefixExists(TreeNode *root, const char *p);
void printWithPrefix(TreeNode *root, const char *p);
void suggestWords(TreeNode *root, const char *p, int n);

/* Member 3: Delete & Count (delete.c) */
int  deleteWord(TreeNode *root, const char *w);
int  countWords(TreeNode *root);
void displayAll(TreeNode *root);
void freeTree(TreeNode *root);

#endif
