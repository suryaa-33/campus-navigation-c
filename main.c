#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 50
#define INF 99999

// -------- STRUCT --------
struct Node
{
    int vertex;
    int weight;
    struct Node *next;
};
struct Node *adjList[MAX];
int visited[MAX];

// -------- NODES --------
char *names[MAX] = {
    "Gymkhana",              // 0
    "Guest House",           // 1
    "Student Parking",       // 2
    "MGR Circle",            // 3
    "Gazebo",                // 4
    "Clock Court",           // 5
    "Aavins",                // 6
    "B Block",               // 7
    "C Block",               // 8
    "V Mart",                // 9
    "AB1",                   // 10
    "Library",               // 11
    "A Block",               // 12
    "D1 Block",              // 13
    "Chota Dhobi (D Block)", // 14
    "D2 Block",              // 15
    "Main Gate",             // 16
    "Admin Block",           // 17
    "MG",                    // 18
    "AB5",                   // 19
    "Swimming Pool",         // 20
    "Health Centre",         // 21
    "E Block",               // 22
    "AB3",                   // 23
    "Secondary Ground",      // 24
    "AB2",                   // 25
    "AB4",                   // 26
    "North Square",          // 27
    "AB1 Portico",           // 28
    "Main Ground"            // 29
};

// -------- EDGE ADDITION --------
void addEdge(int src, int dest, int weight)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->vertex = dest;
    newNode->weight = weight;
    newNode->next = adjList[src];
    adjList[src] = newNode;

    // GRAPH(UNDIRECTED)
    struct Node *newNode2 = (struct Node *)malloc(sizeof(struct Node));
    newNode2->vertex = src;
    newNode2->weight = weight;
    newNode2->next = adjList[dest];
    adjList[dest] = newNode2;
}

// -------- DISPLAY --------
void displayGraph(int n)
{
    printf("\n===== CAMPUS GRAPH =====\n");

    for (int i = 0; i < n; i++)
    {
        printf("\n%-18s -> ", names[i]);

        struct Node *temp = adjList[i];

        while (temp != NULL)
        {
            printf("[%s | %dm]  ", names[temp->vertex], temp->weight);
            temp = temp->next;
        }
    }

    printf("\n\n========================\n");
}

// -------- QUEUE FOR BFS --------
int queue[MAX], front = -1, rear = -1;
void enqueue(int x)
{
    if (front == -1)
        front = 0;
    queue[++rear] = x;
}
int dequeue()
{
    return queue[front++];
}

// -------- BFS --------
void BFS(int start, int n)
{
    for (int i = 0; i < n; i++)
        visited[i] = 0;

    front = rear = -1;

    enqueue(start);
    visited[start] = 1;

    printf("\n===== BFS Traversal =====\n\n");

    while (front <= rear)
    {
        int current = dequeue();
        printf("%s", names[current]);

        struct Node *temp = adjList[current];

        while (temp != NULL)
        {
            if (!visited[temp->vertex])
            {
                enqueue(temp->vertex);
                visited[temp->vertex] = 1;
            }
            temp = temp->next;
        }

        if (front <= rear)
            printf("  ->  ");
    }

    printf("\n\n========================\n");
}

void printPath(int parent[], int j)
{
    if (parent[j] == -1)
        return;

    printPath(parent, parent[j]);
    printf(" -> %s", names[j]);
}

int getIndexByName(char input[])
{
    char tempInput[50];
    strcpy(tempInput, input);
    toLowerCase(tempInput);   

    for(int i = 0; i < 30; i++)
    {
        char tempName[50];
        strcpy(tempName, names[i]);
        toLowerCase(tempName);   

        if(strcmp(tempInput, tempName) == 0)
            return i;
    }
    return -1;
}

void dijkstra(int start, int end, int n)
{
    int dist[MAX], visitedD[MAX], parent[MAX];

    for (int i = 0; i < n; i++)
    {
        dist[i] = INF;
        visitedD[i] = 0;
        parent[i] = -1;
    }

    dist[start] = 0;

    for (int i = 0; i < n - 1; i++)
    {
        int min = INF, u = -1;

        for (int j = 0; j < n; j++)
        {
            if (!visitedD[j] && dist[j] < min)
            {
                min = dist[j];
                u = j;
            }
        }

        if (u == -1)
            break;

        visitedD[u] = 1;

        struct Node *temp = adjList[u];

        while (temp != NULL)
        {
            int v = temp->vertex;
            int weight = temp->weight;

            if (!visitedD[v] && dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                parent[v] = u;
            }

            temp = temp->next;
        }
    }

    // FINAL OUTPUT
    printf("\n====================================\n");
    printf(" SHORTEST ROUTE\n");
    printf("====================================\n");

    printf("\nFrom: %s\nTo  : %s\n", names[start], names[end]);

    if (dist[end] == INF)
    {
        printf("\nNo path found.\n");
        return;
    }

    printf("\nDistance: %dm\n", dist[end]);

    printf("Path: %s", names[start]);
    printPath(parent, end);

    printf("\n\n====================================\n");
}

void showLocations()
{
    printf("\n===== AVAILABLE LOCATIONS =====\n\n");

    for (int i = 0; i < 30; i++)
    {
        printf("%-2d. %s\n", i, names[i]);
    }

    printf("\n===============================\n");
}

void toLowerCase(char str[])
{
    for(int i = 0; str[i]; i++)
        str[i] = tolower(str[i]);
}

int main()
{
    // Initializing graph
    for (int i = 0; i < MAX; i++)
    {
        adjList[i] = NULL;
    }

    // -------- ADDING CAMPUS EDGES --------
    addEdge(0, 1, 130);
    addEdge(1, 2, 90);
    addEdge(2, 3, 90);
    addEdge(3, 4, 50);
    addEdge(4, 5, 50);
    addEdge(5, 6, 170);
    addEdge(6, 7, 80);
    addEdge(7, 8, 200);
    addEdge(8, 9, 400);
    addEdge(9, 10, 100);
    addEdge(10, 0, 70);
    addEdge(5, 11, 120);
    addEdge(0, 12, 50);
    addEdge(12, 13, 80);
    addEdge(13, 14, 130);
    addEdge(15, 0, 150);
    addEdge(2, 16, 150);
    addEdge(16, 11, 90);
    addEdge(16, 17, 90);
    addEdge(2, 11, 180);
    addEdge(11, 18, 150);
    addEdge(18, 5, 130);
    addEdge(5, 19, 300);
    addEdge(5, 20, 300);
    addEdge(19, 21, 100);
    addEdge(21, 7, 70);
    addEdge(8, 22, 550);
    addEdge(23, 10, 90);
    addEdge(24, 6, 170);
    addEdge(10, 24, 160);
    addEdge(23, 24, 130);
    addEdge(6, 25, 120);
    addEdge(25, 7, 120);
    addEdge(7, 26, 230);
    addEdge(26, 27, 280);
    addEdge(27, 23, 30);
    addEdge(25, 8, 170);
    addEdge(25, 26, 190);
    addEdge(26, 8, 180);
    addEdge(10, 28, 60);
    addEdge(28, 29, 70);
    addEdge(29, 3, 120);
    addEdge(28, 0, 80);

    int choice;
    while (1)
    {
        printf("\n============================");
        printf("\n   CAMPUS NAVIGATION MENU");
        printf("\n============================");
        printf("\n1. Display Graph");
        printf("\n2. BFS Traversal");
        printf("\n3. Shortest Path");
        printf("\n4. Show All Locations");
        printf("\n5. Exit");
        printf("\n----------------------------");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            displayGraph(30); // Total nodes
            break;

        case 2:
            BFS(0, 30); // Starting from Gymkhana
            break;

        case 3:
        {
            char src[50], dest[50];

            printf("\nEnter source location: ");
            scanf(" %[^\n]", src);

            printf("Enter destination: ");
            scanf(" %[^\n]", dest);

            int s = getIndexByName(src);
            int d = getIndexByName(dest);

            if (s == -1 || d == -1)
            {
                printf("\nInvalid location name!\n");
            }
            else
            {
                dijkstra(s, d, 30);
            }

            break;
        }

        case 4:
            showLocations();
            break;

        case 5:
            exit(0);

        default:
            printf("Invalid choice\n");
        }
    }
    return 0;
}