#include <stdio.h>
#include <stdlib.h>
#include <memory.h>

typedef struct TreeNode{
    char data;
    struct TreeNode *left;
    struct TreeNode *right;
}TreeNode;

int leaf_sum = 0;
int node_count = 0; 

void preorder(TreeNode *root){ //전위순회
    if (root == NULL) {
        return;
    }
    printf("%d", root->data);
    preorder(root->left);
    preorder(root->right);
}

void inorder(TreeNode *root) { //중위순회
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%d", root->data);
    inorder(root->right);
}

void postorder(TreeNode *root) { //후위순회
    if (root == NULL) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%d", root->data);
}
void preorder_leaf_sum(TreeNode *root){
    if (root == NULL) return;

    if (root->left == NULL && root->right == NULL){
        leaf_sum += root->data;
    }

    preorder_leaf_sum(root->left);
    preorder_leaf_sum(root->right);
}

void postorder_count(TreeNode *root){
    if (root == NULL) return;

    postorder_count(root->left);
    postorder_count(root->right);

    node_count++;
}

int main() {
    TreeNode *A, *B, *C, *D, *E, *F;
    A = (TreeNode*)malloc(sizeof(TreeNode));
    B = (TreeNode*)malloc(sizeof(TreeNode));
    C = (TreeNode*)malloc(sizeof(TreeNode));
    D = (TreeNode*)malloc(sizeof(TreeNode));
    E = (TreeNode*)malloc(sizeof(TreeNode));
    F = (TreeNode*)malloc(sizeof(TreeNode));

    A->data = 15;
    A->left = B;
    A->right = C;

    B->data = 8;
    B->left = D;
    B->right = NULL;

    C->data = 20;
    C->left = E;
    C->right = F;

    D->data = 4;
    D->left = NULL;
    D->right = NULL;

    E->data = 17;
    E->left = NULL;
    E->right = NULL;

    F->data = 25;
    F->left = NULL;
    F->right = NULL;

    printf("전위순회: ");
    preorder(A);
    printf("\n중위순회: ");
    inorder(A);
    printf("\n후위순회: ");
    postorder(A);

    printf("\n\n%d %d %d\n", A->data, A->left->data, A->right->data); //1번

    printf("16보다 큰 데이터는 "); //2번
    if (D->data > 16) printf("%d ", D->data);
    if (B->data > 16) printf("%d ", B->data);
    if (A->data > 16) printf("%d ", A->data);
    if (E->data > 16) printf("%d ", E->data);
    if (C->data > 16) printf("%d ", C->data);
    if (F->data > 16) printf("%d ", F->data);
    printf("입니다.\n");


    preorder_leaf_sum(A);
    printf("\n단말 노드의 합계 = %d\n", leaf_sum);

    postorder_count(A);
    printf("전체 노드의 개수 = %d개\n", node_count);

    free(A);
    free(B);
    free(C);
    free(D);
    free(E);
    free(F);
}