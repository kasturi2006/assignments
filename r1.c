
#include <stdio.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int s, n, w, lost, mode, expected = 1;
    int received[100] = {0};
    int count = 0, frame, ack;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    s = socket(AF_INET, SOCK_DGRAM, 0);

    printf("Enter number of frames: ");
    scanf("%d", &n);

    printf("Enter window size: ");
    scanf("%d", &w);

    printf("Enter lost frame (0 for none): ");
    scanf("%d", &lost);

    printf("1. Go-Back-N  2. Selective Repeat: ");
    scanf("%d", &mode);

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&server, sizeof(server));

    printf("\nReceiver waiting...\n");

    int dropped = 0;

    while(count < n)
    {
        recvfrom(s, &frame, sizeof(frame), 0,
                 (struct sockaddr *)&client, &len);

        printf("Received frame %d\n", frame);

        if(frame == lost && dropped == 0)
        {
            printf("Frame %d lost!\n", frame);
            dropped = 1;
            continue;
        }

        if(mode == 1)  // Go-Back-N
        {
            if(frame == expected)
            {
                ack = frame;
                expected++;
                count++;
            }
            else
            {
                ack = expected - 1;
            }
        }
        else  // Selective Repeat
        {
            if(!received[frame])
            {
                received[frame] = 1;
                count++;
            }
            ack = frame;
        }

        sendto(s, &ack, sizeof(ack), 0,
               (struct sockaddr *)&client, len);

        printf("ACK sent: %d\n", ack);
    }

    close(s);
    return 0;
}
