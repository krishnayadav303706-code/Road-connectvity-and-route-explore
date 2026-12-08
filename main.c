#include <stdio.h>
#include <stdlib.h>

#define MAX 20

struct Node {
    int vertex;
    struct Node* next;
};

struct Node* adj[MAX];
char cities[MAX][50];
int visited[MAX], totalCities = 0;

struct Node* createNode(int v) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}

void addRoad(int src, int dest) {
    struct Node* n1 = createNode(dest);
    n1->next = adj[src];
    adj[src] = n1;

    struct Node* n2 = createNode(src);
    n2->next = adj[dest];
    adj[dest] = n2;
    printf("Road added!\n");
}

void displayGraph() {
    printf("\n--- ROAD CONNECTIVITY ---\n");
    for (int i = 0; i < totalCities; i++) {
        printf("%s -> ", cities[i]);
        for (struct Node* temp = adj[i]; temp; temp = temp->next)
            printf("%s -> ", cities[temp->vertex]);
        printf("NULL\n");
    }
}

void BFS(int start) {
    int queue[MAX], front = 0, rear = 0;
    for (int i = 0; i < totalCities; i++) visited[i] = 0;
    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS Route: ");
    while (front < rear) {
        int cur = queue[front++];
        printf("%s ", cities[cur]);
        for (struct Node* temp = adj[cur]; temp; temp = temp->next) {
            int v = temp->vertex;
            if (!visited[v]) {
                visited[v] = 1;
                queue[rear++] = v;
            }
        }
    }
    printf("\n");
}

void DFS(int vertex) {
    visited[vertex] = 1;
    printf("%s ", cities[vertex]);
    for (struct Node* temp = adj[vertex]; temp; temp = temp->next)
        if (!visited[temp->vertex]) DFS(temp->vertex);
}

int validCity(int c) { return c >= 1 && c <= totalCities; }

int main() {
    int choice, src, dest, start;
    printf("Enter number of cities (Max %d): ", MAX);
    if (scanf("%d", &totalCities) != 1 || totalCities < 1 || totalCities > MAX) {
        printf("Invalid number of cities!\n");
        return 0;
    }
    for (int i = 0; i < totalCities; i++) {
        adj[i] = NULL;
        printf("Enter city %d name: ", i + 1);
        scanf(" %49[^\n]", cities[i]);
    }

    do {
        printf("\n1. Add Road\n2. Display\n3. BFS\n4. DFS\n5. Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Source and destination (1-%d): ", totalCities);
                scanf("%d %d", &src, &dest);
                if (validCity(src) && validCity(dest) && src != dest)
                    addRoad(src - 1, dest - 1);
                else
                    printf("Invalid city numbers!\n");
                break;
            case 2: displayGraph(); break;
            case 3:
                printf("Start city (1-%d): ", totalCities);
                scanf("%d", &start);
                if (validCity(start)) BFS(start - 1);
                else printf("Invalid city number!\n");
                break;
            case 4:
                printf("Start city (1-%d): ", totalCities);
                scanf("%d", &start);
                if (validCity(start)) {
                    for (int i = 0; i < totalCities; i++) visited[i] = 0;
                    printf("DFS Route: ");
                    DFS(start - 1);
                    printf("\n");
                } else printf("Invalid city number!\n");
                break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 5);

    for (int i = 0; i < totalCities; i++) {
        struct Node* temp = adj[i];
        while (temp) {
            struct Node* next = temp->next;
            free(temp);
            temp = next;
        }
    }
    return 0;
}
