#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 50

typedef struct vertex *vertex_pointer;
struct vertex {
    int vertex_num;
    vertex_pointer link;
};

vertex_pointer graph[MAX_VERTICES];
int already_visited[MAX_VERTICES] = {0};

int queue[MAX_VERTICES];
int front = -1;
int rear = -1;

void addq(int s) {
    if (rear == MAX_VERTICES - 1)
        printf("입력 불가\n");
    else
        queue[++rear] = s;
}

int deleteq() {
    if (front == rear) {
        printf("Queue is empty");
        return -1;

    } else
        return queue[++front];
}

void reset_queue() {
    front = -1;
    rear = -1;

    for (int i = 0; i < MAX_VERTICES; i++) {
        already_visited[i] = 0;
    }
}

void Edge(vertex_pointer *graph, int from, int to) {
    vertex_pointer temp = malloc(sizeof(struct vertex));
    temp->vertex_num = to;
    temp->link = graph[from]->link;
    graph[from]->link = temp;
}

bool check_continue() {
    if (front != rear) {
        return true;
    } else {
        return false;
    }
}

void dfs(int s) {
    vertex_pointer v;
    already_visited[s] = 1;
    printf("%d :: ", s);
    for (v = graph[s]; v != NULL; v = v->link) {
        if (already_visited[v->vertex_num] == 0)
            dfs(v->vertex_num);
    }
}

void bfs(int s) {
    int v;
    vertex_pointer now;

    already_visited[s] = 1;
    printf("%d :: ", s);
    addq(s);

    while (check_continue()) {
        v = deleteq();

        for (now = graph[v]; now != NULL; now = now->link) {
            if (already_visited[now->vertex_num] == 0) {
                already_visited[now->vertex_num] = 1;
                printf("%d :: ", now->vertex_num);
                addq(now->vertex_num);
            }
        }
    }
}

int main(void) {
    for (int i = 0; i < MAX_VERTICES; i++) {
        graph[i] = malloc(sizeof(struct vertex));

        graph[i]->vertex_num = i;
        graph[i]->link = NULL;
    }

    Edge(graph, 6, 5);
    Edge(graph, 6, 3);

    Edge(graph, 5, 6);
    Edge(graph, 5, 3);
    Edge(graph, 5, 2);

    Edge(graph, 4, 3);
    Edge(graph, 4, 1);

    Edge(graph, 3, 6);
    Edge(graph, 3, 5);
    Edge(graph, 3, 4);
    Edge(graph, 3, 1);

    Edge(graph, 2, 5);
    Edge(graph, 2, 1);

    Edge(graph, 1, 4);
    Edge(graph, 1, 3);
    Edge(graph, 1, 2);

    printf("DFS 깊이 우선 탐색");
    dfs(1);
    printf("END\n\n");

    reset_queue();

    printf("BFS 너비 우선 탐색");
    bfs(5);
    printf("END\n\n");

    for (int i = 0; i < MAX_VERTICES; i++) {
        vertex_pointer temp;

        while (graph[i] != NULL) {
            temp = graph[i];
            graph[i] = graph[i]->link;
            free(temp);
        }
    }

    return 0;
}
