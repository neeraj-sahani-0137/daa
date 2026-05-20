#include <stdio.h>
#include <stdlib.h>

struct Node {
    int val;
    struct Node* next;
};

struct Graph {
    int numV;
    struct Node** adjLists;
    int* visited;
};

struct Node* createNode(int v) {
    struct Node* newNode = malloc(sizeof(struct Node));
    newNode->val = v;
    newNode->next = NULL;
    return newNode;
}

struct Graph* createGraph(int v) {
    struct Graph* graph = malloc(sizeof(struct Graph));
    graph->numV = v;
    graph->adjLists = malloc(v * sizeof(struct Node*));
    graph->visited = malloc(v * sizeof(int));

    for (int i = 0; i < v; i++) {
        graph->adjLists[i] = NULL;
        graph->visited[i] = 0;
    }
    return graph;
}

void addEdge(struct Graph* graph, int src, int dest) {
    struct Node* newNode = createNode(dest);
    newNode->next = graph->adjLists[src];
    graph->adjLists[src] = newNode;

    // For undirected graph
    newNode = createNode(src);
    newNode->next = graph->adjLists[dest];
    graph->adjLists[dest] = newNode;
}

void bfs(struct Graph* graph, int start) {
    int queue[graph->numV];
    int front = 0, rear = 0;

    graph->visited[start] = 1;
    queue[rear++] = start;

    printf("BFS: ");
    while (front < rear) {
        int curr = queue[front++];
        printf("%d ", curr);

        struct Node* temp = graph->adjLists[curr];
        while (temp) {
            int adjV = temp->val;
            if (!graph->visited[adjV]) {
                graph->visited[adjV] = 1;
                queue[rear++] = adjV;
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

void dfs(struct Graph* graph, int v) {
    graph->visited[v] = 1;
    printf("%d ", v);

    struct Node* temp = graph->adjLists[v];
    while (temp) {
        int adjV = temp->val;
        if (!graph->visited[adjV]) {
            dfs(graph, adjV);
        }
        temp = temp->next;
    }
}

void resetVisited(struct Graph* graph) {
    for (int i = 0; i < graph->numV; i++) {
        graph->visited[i] = 0;
    }
}

int main() {
    struct Graph* g = createGraph(5);
    addEdge(g, 0, 1);
    addEdge(g, 0, 2);
    addEdge(g, 1, 3);
    addEdge(g, 2, 4);

    bfs(g, 0);

    resetVisited(g);
    printf("DFS: ");
    dfs(g, 0);
    printf("\n");

    return 0;
}
