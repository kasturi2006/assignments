
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int server, client;
    char msg[100];

    struct sockaddr_in addr;

    server = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (struct sockaddr*)&addr, sizeof(addr));

    listen(server, 5);

    printf("Server waiting for client...\n");

    client = accept(server, NULL, NULL);

    printf("Client connected!\n");

    strcpy(msg, "Welcome to TCP Server!");

    send(client, msg, strlen(msg)+1, 0);

    while(1)
    {
        memset(msg, 0, sizeof(msg));

        recv(client, msg, sizeof(msg), 0);

        if(strcmp(msg, "exit") == 0)
        {
            printf("Client disconnected\n");
            break;
        }

        printf("Client: %s\n", msg);

        strcpy(msg, "Message received");

        send(client, msg, strlen(msg)+1, 0);
    }

    close(client);
    close(server);

    return 0;
}
