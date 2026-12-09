
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9001
#define N 5
#define INF 999

int graph[N][N] = {
    {0, 2, 4, INF, INF},
    {2, 0, 1, 7, INF},
    {4, 1, 0, 3, 5},
    {INF, 7, 3, 0, 2},
    {INF, INF, 5, 2, 0}
};

void dijkstra(int src, int dest, char result[])
{
    int dist[N], visited[N] = {0}, parent[N];
    int i, j, u, min;

    for(i = 0; i < N; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[src] = 0;

    for(i = 0; i < N; i++) {
        min = INF;
        u = -1;

        for(j = 0; j < N; j++) {
            if(!visited[j] && dist[j] < min) {
                min = dist[j];
                u = j;
            }
        }

        if(u == -1) break;

        visited[u] = 1;

        for(j = 0; j < N; j++) {
            if(graph[u][j] != INF &&
               dist[u] + graph[u][j] < dist[j]) {
                dist[j] = dist[u] + graph[u][j];
                parent[j] = u;
            }
        }
    }

    if(dist[dest] == INF) {
        strcpy(result, "No path found");
        return;
    }

    int path[N], count = 0;
    int temp = dest;

    while(temp != -1) {
        path[count++] = temp;
        temp = parent[temp];
    }

    sprintf(result, "Cost = %d, Path = ", dist[dest]);

    for(i = count - 1; i >= 0; i--) {
        char node = 'A' + path[i];
        char part[10];
        sprintf(part, "%c", node);
        strcat(result, part);

        if(i > 0) strcat(result, " -> ");
    }
}

void rip(int src, int dest, char result[])
{
    int dist[N], next[N];
    int i, j, changed;

    for(i = 0; i < N; i++) {
        dist[i] = INF;
        next[i] = -1;
    }

    dist[src] = 0;

    for(i = 0; i < N - 1; i++) {
        changed = 0;

        for(j = 0; j < N; j++) {
            int k;

            for(k = 0; k < N; k++) {
                if(graph[j][k] != INF &&
                   dist[j] != INF &&
                   dist[j] + graph[j][k] < dist[k]) {

                    dist[k] = dist[j] + graph[j][k];
                    next[k] = j;
                    changed = 1;
                }
            }
        }

        if(!changed) break;
    }

    if(dist[dest] == INF) {
        strcpy(result, "No path found");
        return;
    }

    int path[N], count = 0;
    int temp = dest;

    while(temp != src && temp != -1 && count < N) {
        path[count++] = temp;
        temp = next[temp];
    }

    if(temp == -1) {
        strcpy(result, "No path found");
        return;
    }

    path[count++] = src;

    sprintf(result, "Cost = %d, Path = ", dist[dest]);

    for(i = count - 1; i >= 0; i--) {
        char part[10];
        sprintf(part, "%c", 'A' + path[i]);
        strcat(result, part);

        if(i > 0) strcat(result, " -> ");
    }
}

int main()
{
    int server, client;
    int choice, src, dest;
    char result[200];

    struct sockaddr_in address;
    socklen_t len = sizeof(address);

    server = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(server, (struct sockaddr *)&address, sizeof(address));
    listen(server, 5);

    printf("Routing server waiting...\n");

    client = accept(server, (struct sockaddr *)&address, &len);

    recv(client, &choice, sizeof(choice), 0);
    recv(client, &src, sizeof(src), 0);
    recv(client, &dest, sizeof(dest), 0);

    if(src < 0 || src >= N || dest < 0 || dest >= N) {
        strcpy(result, "Invalid router number");
    }
    else if(choice == 1 || choice == 3) {
        dijkstra(src, dest, result);
    }
    else if(choice == 2) {
        rip(src, dest, result);
    }
    else {
        strcpy(result, "Invalid choice");
    }

    send(client, result, sizeof(result), 0);

    printf("Result: %s\n", result);

    close(client);
    close(server);

    return 0;
}
