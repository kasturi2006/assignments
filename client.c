
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9001

int main()
{
    int sock, choice, src, dest;
    char result[200];

    struct sockaddr_in server;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    printf("1. Shortest Path Routing\n");
    printf("2. RIP\n");
    printf("3. OSPF\n");

    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("Enter source router (A=0, B=1, C=2, D=3, E=4): ");
    scanf("%d", &src);

    printf("Enter destination router (0-4): ");
    scanf("%d", &dest);

    send(sock, &choice, sizeof(choice), 0);
    send(sock, &src, sizeof(src), 0);
    send(sock, &dest, sizeof(dest), 0);

    recv(sock, result, sizeof(result), 0);

    printf("\nRouting Result: %s\n", result);

    close(sock);

    return 0;
}
