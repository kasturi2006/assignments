
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sock;
    char msg[100];

    struct sockaddr_in server;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr*)&server, sizeof(server));

    recv(sock, msg, sizeof(msg), 0);

    printf("Server: %s\n", msg);

    while(1)
    {
        printf("Enter message: ");
        fgets(msg, sizeof(msg), stdin);

        msg[strcspn(msg, "\n")] = '\0';

        send(sock, msg, strlen(msg)+1, 0);

        if(strcmp(msg, "exit") == 0)
            break;

        memset(msg, 0, sizeof(msg));

        recv(sock, msg, sizeof(msg), 0);

        printf("Server: %s\n", msg);
    }

    close(sock);

    return 0;
}
