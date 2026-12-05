#include <stdio.h>
#include <string.h>
#include "tree.h"

/* Copy input into buf and normalize it. Returns 1 if valid. */
static int prepare(const char *in, char *buf) {
    if (!in || in[0] == '\0' || strlen(in) > MAX_LEN) return 0;
    strcpy(buf, in);
    return normalize(buf);
}

/* Walk down the tree following the prefix. NULL if the path is missing. */
TreeNode* findNode(TreeNode *root, const char *p) {
    if (!root || !p) return NULL;
    TreeNode *cur = root;
    for (int i = 0; p[i] != '\0'; i++) {
        int idx = p[i] - 'a';
        if (idx < 0 || idx >= ALPHA) return NULL;
        if (!cur->child[idx]) return NULL;
        cur = cur->child[idx];
    }
    return cur;
}

/* Exact word lookup: path must exist AND isEnd must be set. O(L) */
int searchWord(TreeNode *root, const char *w) {
    char buf[MAX_LEN + 1];
    if (!prepare(w, buf)) return 0;
    TreeNode *n = findNode(root, buf);
    return (n != NULL && n->isEnd);
}

/* Prefix lookup: path only. O(L) */
int prefixExists(TreeNode *root, const char *p) {
    char buf[MAX_LEN + 1];
    if (!prepare(p, buf)) return 0;
    return findNode(root, buf) != NULL;
}

/* DFS: append letter going down, print when isEnd is set.
   max <= 0 means no limit. Children visited a..z => alphabetical output. */
static void dfs(TreeNode *node, char *buf, int len, int *count, int max) {
    if (!node || (max > 0 && *count >= max)) return;
    if (node->isEnd) {
        buf[len] = '\0';
        printf("  %d. %s\n", ++(*count), buf);
    }
    for (int i = 0; i < ALPHA; i++) {
        if (node->child[i] && len < MAX_LEN) {
            buf[len] = (char)('a' + i);
            dfs(node->child[i], buf, len + 1, count, max);
        }
    }
}

static void showWords(TreeNode *root, const char *p, int max) {
    char buf[MAX_LEN + 2];
    int count = 0;
    if (!prepare(p, buf)) {
        printf("  Invalid prefix (use letters a-z only).\n");
        return;
    }
    TreeNode *node = findNode(root, buf);
    if (node) dfs(node, buf, (int)strlen(buf), &count, max);
    if (count == 0) printf("  No words found with prefix \"%s\".\n", buf);
}

void printWithPrefix(TreeNode *root, const char *p) {
    printf("Words starting with \"%s\":\n", p ? p : "");
    showWords(root, p, 0);
}

void suggestWords(TreeNode *root, const char *p, int n) {
    printf("Top %d suggestions for \"%s\":\n", n, p ? p : "");
    showWords(root, p, n);
}
