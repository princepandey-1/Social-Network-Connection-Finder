
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

// Adjacency List Node
struct Node {
    int id;
    struct Node* next;
};

char users[MAX][30];
struct Node* adj[MAX];
int n = 0;

// 1. Add User
void addUser() {
    if (n == MAX) {
        printf("User limit reached!\n");
        return;
    }

    printf("Enter user name: ");
    scanf(" %29[^\n]", users[n]);

    adj[n] = NULL;
    n++;

    printf("User added successfully!\n");
}

// 2. Add Connection
void addConnection() {
    int a, b;

    printf("Enter two user IDs: ");
    scanf("%d%d", &a, &b);

    if (a < 1 || b < 1 || a > n || b > n || a == b) {
        printf("Invalid user IDs!\n");
        return;
    }

    a--;
    b--;

    struct Node* p = adj[a];
    while (p != NULL) {
        if (p->id == b) {
            printf("Connection already exists!\n");
            return;
        }
        p = p->next;
    }

    struct Node* x = malloc(sizeof(struct Node));
    x->id = b;
    x->next = adj[a];
    adj[a] = x;

    struct Node* y = malloc(sizeof(struct Node));
    y->id = a;
    y->next = adj[b];
    adj[b] = y;

    printf("Connection added successfully!\n");
}

// 3. Display Network
void displayNetwork() {
    for (int i = 0; i < n; i++) {
        printf("\n%s -> ", users[i]);

        struct Node* p = adj[i];

        while (p != NULL) {
            printf("%s -> ", users[p->id]);
            p = p->next;
        }
        printf("NULL\n");
    }
}

// 4. BFS Traversal
void BFS(int start) {
    int visited[MAX] = {0};
    int queue[MAX];
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS: ");

    while (front < rear) {
        int u = queue[front++];
        printf("%s ", users[u]);

        struct Node* p = adj[u];

        while (p != NULL) {
            int v = p->id;

            if (!visited[v]) {
                visited[v] = 1;
                queue[rear++] = v;
            }
            p = p->next;
        }
    }
    printf("\n");
}

// 5. DFS Traversal
void DFS(int u, int visited[]) {
    visited[u] = 1;
    printf("%s ", users[u]);

    struct Node* p = adj[u];

    while (p != NULL) {
        if (!visited[p->id]) {
            DFS(p->id, visited);
        }
        p = p->next;
    }
}

// 6. Main Function
int main() {
    int choice, start;
    int visited[MAX];

    do {
        printf("\n\n--- SOCIAL NETWORK CONNECTION FINDER ---\n");
        printf("1. Add User\n");
        printf("2. Add Connection\n");
        printf("3. Display Network\n");
        printf("4. BFS Traversal\n");
        printf("5. DFS Traversal\n");
        printf("0. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addUser();
                break;

            case 2:
                addConnection();
                break;

            case 3:
                displayNetwork();
                break;

            case 4:
                printf("Enter starting user ID: ");
                scanf("%d", &start);

                if (start < 1 || start > n)
                    printf("Invalid ID!\n");
                else
                    BFS(start - 1);
                break;

            case 5:
                printf("Enter starting user ID: ");
                scanf("%d", &start);

                if (start < 1 || start > n) {
                    printf("Invalid ID!\n");
                } else {
                    memset(visited, 0, sizeof(visited));
                    printf("DFS: ");
                    DFS(start - 1, visited);
                    printf("\n");
                }
                break;

            case 0:
                printf("Thank you!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);

    return 0;
}
