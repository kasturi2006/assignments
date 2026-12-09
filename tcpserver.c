
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define PORT 9002

int main()
{
    int server, client;
    char buffer[1024];
    long total = 0;
    int n;

    struct sockaddr_in addr;
    struct timeval start, end;

    server = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (struct sockaddr *)&addr, sizeof(addr));
    listen(server, 5);

    printf("TCP server waiting...\n");

    client = accept(server, NULL, NULL);

    gettimeofday(&start, NULL);

    while((n = recv(client, buffer, sizeof(buffer), 0)) > 0) {
        total += n;
    }

    gettimeofday(&end, NULL);

    double time = (end.tv_sec - start.tv_sec) +
                  (end.tv_usec - start.tv_usec) / 1000000.0;

    printf("\nTCP Data Received\n");
    printf("Total bytes: %ld\n", total);
    printf("Time taken: %.4f seconds\n", time);

    if(time > 0)
        printf("Throughput: %.2f KB/sec\n",
               total / 1024.0 / time);

    close(client);
    close(server);

    return 0;
}
