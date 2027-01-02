#include <stddef.h>

static void inorder(struct TreeNode* node,
                    struct TreeNode** prev,
                    struct TreeNode** first,
                    struct TreeNode** second) {
    if (!node) {
        return;
    }

    inorder(node->left, prev, first, second);

    if (*prev && (*prev)->val > node->val) {
        if (!*first) {
            *first = *prev;
        }
        *second = node;
    }
    *prev = node;

    inorder(node->right, prev, first, second);
}

void recoverTree(struct TreeNode* root) {
    struct TreeNode* prev = NULL;
    struct TreeNode* first = NULL;
    struct TreeNode* second = NULL;

    inorder(root, &prev, &first, &second);

    if (first && second) {
        int tmp = first->val;
        first->val = second->val;
        second->val = tmp;
    }
}
