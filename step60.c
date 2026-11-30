#include <stdio.h>
#include <stdlib.h>

// 1. 숫자 데이터를 저장하기 위해 char에서 int로 수정했습니다.
typedef struct TreeNode {
    int data;                
    struct TreeNode *left;    
    struct TreeNode *right;   
} TreeNode;

TreeNode* root = NULL;
int choice, val;

TreeNode* search(TreeNode* node, int key) {
    while (node != NULL) {
        if (node->data == key) {
            return node;
        }
        else if (node->data > key) {
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    return NULL; 
}

TreeNode* search_rec(TreeNode* node, int key) {
    if (node == NULL || node->data == key) {
        return node; 
    }
    if (node->data > key) {
        return search_rec(node->left, key);
    }
    else {
        return search_rec(node->right, key);    
    }
}

TreeNode* insert_node(TreeNode* node, int key) {
    if (node == NULL) {
        TreeNode* temp = (TreeNode*)malloc(sizeof(TreeNode));
        temp->data = key;
        temp->left = temp->right = NULL;
        return temp;
    }
    if (key < node->data) {
        node->left = insert_node(node->left, key);
    }
    else if (key > node->data) {
        node->right = insert_node(node->right, key);
    }
    return node;
}

TreeNode* get_min_node(TreeNode* node) {
    TreeNode* current = node;
    while (current != NULL && current->left != NULL) {
        current = current->left;
    }
    return current;
}

TreeNode* delete_node(TreeNode* root, int key) {
    if (root == NULL ) return NULL;

    if (key < root->data) {
        root->left = delete_node(root->left, key);
    }
    else if (key > root->data) {
        root->right = delete_node(root->right, key);
    }
    else {
        if (root->left == NULL) {
            TreeNode* temp = root->right; 
            free(root);           
            return temp;                
        }
        else if (root->right == NULL) {
            TreeNode* temp = root->left; 
            free(root);           
            return temp;                
        }
        
        TreeNode* temp = get_min_node(root->right);
        root->data = temp->data;
        root->right = delete_node(root->right, temp->data);
    }
    return root;
}

// 2. inorder 함수 수정: root 대신 node를 사용해야 정상적으로 순회합니다. %d 로 출력합니다.
void inorder(TreeNode *node){
    if (node == NULL) {
        return;
    }
    inorder(node->left);
    printf("%d ", node->data); // %c 대신 %d 사용, 띄어쓰기 추가
    inorder(node->right);
}

int main() {
    
    // [미션 1] 도감 초기화 및 초기 데이터 삽입
    int init_data[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 75};
    int init_size = sizeof(init_data) / sizeof(init_data[0]);

    printf("=== 몬스터 도감 초기화 중 ===\n");
    for(int i = 0; i < init_size; i++) {
        root = insert_node(root, init_data[i]);
    }
    
    printf("초기 데이터 삽입 완료!\n");
    printf("초기 도감 상태 (중위 순회 예상: 20 30 35 40 45 50 60 70 75 80)\n");
    printf("현재 출력 결과: ");
    inorder(root);
    printf("\n");

    // ==========================================
    // [미션 3] 도감 업데이트 (Delete) 자동 테스트 구간
    // ==========================================
    printf("\n=== [미션 3] 몬스터 도감 업데이트 (삭제 테스트) ===\n");
    
    // [Case 1] 단말 노드 삭제: 20번
    root = delete_node(root, 20);
    printf("20번 삭제 후 도감: ");
    inorder(root);
    printf("\n");

    // [Case 2] 자식이 1개인 노드 삭제: 80번 (왼쪽 자식 75 보유)
    root = delete_node(root, 80);
    printf("80번 삭제 후 도감: ");
    inorder(root);
    printf("\n");

    // [Case 3] 자식이 2개인 노드 삭제: 30번
    root = delete_node(root, 30);
    printf("30번 삭제 후 도감: ");
    inorder(root);
    printf("\n");
    // ==========================================

    // 메인 테스트 메뉴 시작
    while (1) {
        printf("\n=== 이진탐색트리(BST) 테스트 메뉴 ===\n");
        printf("1. 데이터 삽입\n");
        printf("2. 데이터 탐색\n");
        printf("3. 데이터 삭제\n");
        printf("4. 현재 트리 출력 (중위 순회)\n");
        printf("0. 프로그램 종료\n");
        printf("메뉴를 선택하세요: ");
        scanf("%d", &choice);
    
        if (choice == 1) {
            printf("삽입할 숫자를 입력하세요: ");
            scanf("%d", &val);
            root = insert_node(root, val);
            printf("[%d] 삽입 완료!\n", val);
        }
        else if (choice == 2) {
            printf("탐색할 숫자를 입력하세요: ");
            scanf("%d", &val);
            if (search_rec(root, val) != NULL) {
                printf("탐색 성공! [%d]번 몬스터가 도가에 있습니다!\n", val);
            } else {
                printf("탐색 실패! [%d]번 몬스터를 찾을 수 없습니다.\n", val);
            }
        }
        else if (choice == 3) {
            printf("삭제할 숫자를 입력하세요: ");
            scanf("%d", &val);
            if (search_rec(root, val) != NULL) {
                root = delete_node(root, val);
                printf("[%d]번 삭제 후 도감: \n", val);

                if (root == NULL)
                    printf("트리가 비었습니다");
                else {
                    inorder(root);
                    printf("\n");
                }
        }else {
            printf("탐색 실패: %d번 몬스터를 찾을 수 없습니다\n", val);
        }
        }  
        else if (choice == 4) {
            printf("현재 트리 (오름차순): ");
            if (root == NULL) {
                printf("트리가 비어있습니다.");
            } else {
                inorder(root);
                printf("\n");
            }
        }
        else if (choice == 0) {
            printf("프로그램을 종료합니다.\n");
            break;
        }
        else {
            printf("잘못된 입력입니다. 다시 선택해주세요.\n");
        }
    }

    return 0;
}