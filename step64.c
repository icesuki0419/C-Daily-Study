#include <stdio.h>

#define MAX 6

typedef struct GraphType {
    int n;
    int adj_mat[MAX][MAX];
} GraphType;

char* names[MAX] = {"정문", "본관", "운동장", "체육관", "급식실", "도서관"};

void init(GraphType* g) {
    g->n = MAX;
    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++)
            g->adj_mat[i][j] = 0;
}

void insert_edge(GraphType* g, int u, int v) {
    if (u >= g->n || v >= g->n) {
        printf("정점 번호 오류입니다.\n");
        return;
    }
    g->adj_mat[u][v] = 1;
    g->adj_mat[v][u] = 1;
}

void print_adj_mat(GraphType* g) {
    printf("현재 그래프의 인접 행렬 상태:\n");
    for (int i = 0; i < g->n; i++) {
        for (int j = 0; j < g->n; j++) {
            printf("%d ", g->adj_mat[i][j]);
        }
        printf("\n");
    }
}

int main() {
    GraphType g;
    init(&g);

    insert_edge(&g, 0, 1);
    insert_edge(&g, 0, 2);
    insert_edge(&g, 1, 4);
    insert_edge(&g, 1, 5);
    insert_edge(&g, 2, 3);
    insert_edge(&g, 3, 4);
    insert_edge(&g, 4, 5);

    print_adj_mat(&g);

    printf("\n");
    
    if (g.adj_mat[1][4] == 1)
        printf("본관과 급식실은 연결되어 있음\n");
    else
        printf("본관과 급식실은 연결되어 있지 않음\n");

    printf("\n정문과 연결된 곳: ");
    for (int i = 0; i < g.n; i++) {
        if (g.adj_mat[0][i] == 1)
            printf("%s ", names[i]);
    }

    int count = 0;
    printf("\n\n급식실과 연결된 곳: ");
    for (int i = 0; i < g.n; i++) {
        if (g.adj_mat[4][i] == 1) {
            printf("%s ", names[i]);
            count++;
        }
    }
    printf("\n연결 개수: %d\n", count);

    return 0;
}