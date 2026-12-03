#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

// 업무비용 합
int total_cost(TreeNode* root) {
    if (root == NULL)
        return 0;

    return root->data + total_cost(root->left) + total_cost(root->right);
}

// 최종업무비용 합
int final_cost(TreeNode* root) {
    if (root == NULL)
        return 0;

    if (root->left == NULL && root->right == NULL)
        return root->data;

    return final_cost(root->left) + final_cost(root->right);
}

// 최대 누적비용
int max_cost(TreeNode* root) {
    if (root == NULL)
        return 0;

    int left = max_cost(root->left);
    int right = max_cost(root->right);

    return root->data + (left > right ? left : right);
}

int main() {
    TreeNode *A, *B, *C, *D, *E, *F, *G;
    A = (TreeNode*)malloc(sizeof(TreeNode));
    B = (TreeNode*)malloc(sizeof(TreeNode));
    C = (TreeNode*)malloc(sizeof(TreeNode));
    D = (TreeNode*)malloc(sizeof(TreeNode));
    E = (TreeNode*)malloc(sizeof(TreeNode));
    F = (TreeNode*)malloc(sizeof(TreeNode));
    G = (TreeNode*)malloc(sizeof(TreeNode));

    A->data=10;
    A->left = B;
    A->right = C;

    B->data = 20;
    B->left = D;
    B->right = E;

    C->data = 30;
    C->left = F;
    C->right = NULL;

    D->data = 40;
    D->left = NULL;
    D->right = NULL;

    E->data = 50;
    E->left = NULL;
    E->right = NULL;

    F->data = 60;
    F->left = NULL;
    F->right = G;

    G->data = 70;
    G->left = NULL;
    G->right = NULL;

    printf("TotalCost : %d\n", total_cost(A));
    printf("FinalCost : %d\n", final_cost(A));
    printf("MaxCost : %d\n", max_cost(A));

    
    return 0;
}