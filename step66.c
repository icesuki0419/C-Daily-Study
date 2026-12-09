#include <stdio.h>

#define MAX 6  
#define TRUE 1
#define FALSE 0

int visited[MAX]; // 방문 기록지 (전역 변수로 선언)
const char* city_names[] = {"서울", "도쿄", "방콕", "파리", "런던", "뉴욕"};

// --- BFS를 위한 큐(Queue) 구현 ---
typedef struct {
    int queue[MAX];
    int front, rear;
} QueueType;

void init_queue(QueueType* q) {
    q->front = q->rear = 0;
}

void enqueue(QueueType* q, int item) {
    q->queue[(++(q->rear)) % MAX] = item;
}

int dequeue(QueueType* q) {
    return q->queue[(++(q->front)) % MAX];
}

int is_empty(QueueType* q) {
    return q->front == q->rear;
}
// ------------------------------

typedef struct GraphType {
    int n; // 정점의 개수
    int adj_mat[MAX][MAX]; 
} GraphType;

// 그래프 초기화
void init(GraphType* g) {
    g->n = MAX;
    for (int i = 0; i < MAX; i++) {
        visited[i] = FALSE; // 방문 기록지도 초기화
        for (int j = 0; j < MAX; j++)
            g->adj_mat[i][j] = 0;
    }
}

// 간선 삽입 (무방향 그래프)
void insert_edge(GraphType* g, int u, int v) {
    g->adj_mat[u][v] = 1;
    g->adj_mat[v][u] = 1;
}

// DFS 함수
void dfs_mat(GraphType* g, int v) {
    visited[v] = TRUE;                // 1단계: 방문 도장 찍기
    printf("%s ", city_names[v]);      // 방문한 도시 이름 출력

    for (int w = 0; w < g->n; w++) {  // 2단계: 0번부터 친구 찾기
        // 연결되어 있고(&&), 아직 안 가봤다면(!visited)
        if (g->adj_mat[v][w] == 1 && !visited[w]) { 
            dfs_mat(g, w);            // 3단계: 그 친구네 집으로 깊게 들어가기 (재귀)
        }
    }
}

// BFS
void bfs_mat(GraphType* g, int v) {
    QueueType q;
    init_queue(&q);

    visited[v] = TRUE;          // 시작 노드 방문 표시
    printf("%s ", city_names[v]);
    enqueue(&q, v);             // 큐에 삽입

    while (!is_empty(&q)) {
        v = dequeue(&q);        // 큐에서 정점 추출
        for (int w = 0; w < g->n; w++) {
            // 연결되어 있고 방문하지 않았다면
            if (g->adj_mat[v][w] == 1 && !visited[w]) {
                visited[w] = TRUE;
                printf("%s ", city_names[w]);
                enqueue(&q, w);
            }
        }
    }
}

int main() {
    GraphType g;
    init(&g); // 초기화

    
    insert_edge(&g, 0, 1); insert_edge(&g, 0, 2); 
    insert_edge(&g, 1, 3);                         
    insert_edge(&g, 2, 3); insert_edge(&g, 2, 4); 
    insert_edge(&g, 3, 4); insert_edge(&g, 3, 5); 
    insert_edge(&g, 4, 5);                         

    // 2-2
    printf("--- 직항확인 (서울 -> 런던) ---\n");
    if (g.adj_mat[0][4] == 1) printf("결과 : 직항 있음\n");
    else printf("결과 : 직항 없음\n");

    // 2-3
    printf("\n--- 서울 연결도시 검색 ---\n");
    int count = 0;
    for (int i = 0; i < MAX; i++) {
        if (g.adj_mat[0][i] == 1) { 
            printf("연결도시 : %s\n", city_names[i]);
            count++;
        }
    }
    printf("총 연결 도시 수 : %d개\n", count);

    // 3-1
    printf("\n--- DFS 공연순서 ---\n");
    for(int i=0; i<MAX; i++) visited[i] = FALSE; // 방문 기록지 초기화
    dfs_mat(&g, 0); 
    printf("\n");

    // 3-2 
    printf("\n--- BFS 공연순서 ---\n");
    for(int i=0; i<MAX; i++) visited[i] = FALSE; // 방문 기록지 초기화
    bfs_mat(&g, 0);
    printf("\n");

    // 3-3 
    printf("\n--- 데이터 매칭 (인덱스 3) ---\n");
    printf("%s와 연결된 도시: ", city_names[3]);
    int first = 1;
    for (int i = 0; i < MAX; i++) {
        if (g.adj_mat[3][i] == 1) {
            if (!first) printf(" ");
            printf("%s", city_names[i]);
            first = 0;
        }
    }
    printf("\n");

    return 0;
}