
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define PORT 9003
#define PACKETS 100
#define SIZE 1024

int main()
{
    int sock, i;
    char buffer[SIZE];

    struct sockaddr_in server;
    struct timeval start, end;

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    memset(buffer, 'A', SIZE);

    gettimeofday(&start, NULL);

    for(i = 0; i < PACKETS; i++) {
        if(sendto(sock, buffer, SIZE, 0,
                  (struct sockaddr *)&server,
                  sizeof(server)) < 0) {
            perror("Send failed");
            close(sock);
            return 1;
        }
    }

    gettimeofday(&end, NULL);

    double time = (end.tv_sec - start.tv_sec) +
                  (end.tv_usec - start.tv_usec) / 1000000.0;

    printf("UDP: Sent %d packets\n", PACKETS);
    printf("Total data: %d bytes\n", PACKETS * SIZE);
    printf("Sending time: %.4f seconds\n", time);

    close(sock);

    return 0;
}
