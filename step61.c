#include <stdio.h>
#include <stdlib.h>

// 이진트리의 노드를 표현하는 구조체 정의
typedef struct TreeNode {
    char data;                // 노드에 저장될 데이터
    struct TreeNode *left;    // 왼쪽 자식 포인터
    struct TreeNode *right;   // 오른쪽 자식 포인터
} TreeNode;


/* ==========================
   노드 개수 계산
   ========================== */
int count_node(TreeNode* root) {
    // 노드가 없으면 0개
    if (root == NULL)
        return 0;

    // 자기 자신(1) + 왼쪽 서브트리 + 오른쪽 서브트리
    return 1 + count_node(root->left) + count_node(root->right);
}

/* ==========================
   단말(leaf) 노드 개수 계산
   ========================== */
int count_leaf(TreeNode* root) {
    // 노드가 없으면 단말도 없음
    if (root == NULL)
        return 0;

    // 왼쪽, 오른쪽 자식이 모두 없으면 단말 노드
    if (root->left == NULL && root->right == NULL)
        return 1;

    // 단말이 아니면 왼쪽 + 오른쪽 결과 합
    return count_leaf(root->left) + count_leaf(root->right);
}

/* ==========================
   트리 높이 계산
   ========================== */
int calc_height(TreeNode* root) {
    // 노드가 없으면 높이 0
    if (root == NULL)
        return 0;

    // 왼쪽과 오른쪽 서브트리 높이 계산
    int left_h = calc_height(root->left);
    int right_h = calc_height(root->right);

    // 더 큰 쪽에 1(현재 노드) 추가
    return (left_h > right_h ? left_h : right_h) + 1;
}


int main() {

    TreeNode *A, *B, *C, *D, *E;

    // 노드 메모리 할당
    A = (TreeNode*)malloc(sizeof(TreeNode));
    B = (TreeNode*)malloc(sizeof(TreeNode));
    C = (TreeNode*)malloc(sizeof(TreeNode));
    D = (TreeNode*)malloc(sizeof(TreeNode));
    E = (TreeNode*)malloc(sizeof(TreeNode));

    /*
            A
           / \
          B   C
         / \
        D   E
    */

    // 데이터 저장
    A->data = 'A';
    B->data = 'B';
    C->data = 'C';
    D->data = 'D';
    E->data = 'E';

    // 트리 연결
    A->left = B;
    A->right = C;

    B->left = D;
    B->right = E;

    C->left = NULL;
    C->right = NULL;

    D->left = NULL;
    D->right = NULL;

    E->left = NULL;
    E->right = NULL;

    // ===== 결과 출력 =====
    printf("노드 개수   : %d\n", count_node(A));
    printf("단말 개수   : %d\n", count_leaf(A));
    printf("트리 높이   : %d\n", calc_height(A));

    // 메모리 해제 (자식 → 부모 순서)
    free(D);
    free(E);
    free(B);
    free(C);
    free(A);

    return 0;
}