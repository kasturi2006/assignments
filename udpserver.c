
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <sys/socket.h>

#define PORT 9003
#define PACKETS 100

int main()
{
    int sock, n, count = 0;
    char buffer[1024];

    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);
    struct timeval timeout, start, end;

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (struct sockaddr *)&server, sizeof(server));

    timeout.tv_sec = 2;
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
               &timeout, sizeof(timeout));

    printf("UDP server waiting...\n");

    gettimeofday(&start, NULL);

    while(count < PACKETS) {
        n = recvfrom(sock, buffer, sizeof(buffer), 0,
                     (struct sockaddr *)&client, &len);

        if(n < 0)
            break;

        count++;
    }

    gettimeofday(&end, NULL);

    double time = (end.tv_sec - start.tv_sec) +
                  (end.tv_usec - start.tv_usec) / 1000000.0;

    printf("\nUDP Data Received\n");
    printf("Packets received: %d\n", count);
    printf("Packets lost: %d\n", PACKETS - count);
    printf("Bytes received: %d\n", count * 1024);
    printf("Time taken: %.4f seconds\n", time);

    if(time > 0)
        printf("Throughput: %.2f KB/sec\n",
               count * 1024.0 / 1024.0 / time);

    close(sock);

    return 0;
}
