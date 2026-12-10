
#include <stdio.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

int main()
{
    int s, n, w, lost, mode;
    int frame, ack, received[100] = {0};
    int start, end, i, missing;

    struct sockaddr_in server;
    socklen_t len = sizeof(server);

    s = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    struct timeval timeout;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;

    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               &timeout, sizeof(timeout));

    printf("Enter number of frames: ");
    scanf("%d", &n);

    printf("Enter window size: ");
    scanf("%d", &w);

    printf("Enter lost frame (0 for none): ");
    scanf("%d", &lost);

    printf("1. Go-Back-N  2. Selective Repeat: ");
    scanf("%d", &mode);

    printf("\nSender started...\n");

    for(start = 1; start <= n; start += w)
    {
        end = start + w - 1;
        if(end > n)
            end = n;

        printf("\nSending window: ");

        for(i = start; i <= end; i++)
        {
            frame = i;
            printf("%d ", frame);

            sendto(s, &frame, sizeof(frame), 0,
                   (struct sockaddr *)&server, len);
        }

        printf("\nWaiting for ACKs...\n");

        // Receive ACKs for the window
        for(i = start; i <= end; i++)
        {
            if(recvfrom(s, &ack, sizeof(ack), 0,
                        (struct sockaddr *)&server, &len) < 0)
                break;

            if(ack > 0 && ack <= n)
                received[ack] = 1;

            printf("ACK received: %d\n", ack);
        }

        // Retransmit missing frames
        for(i = start; i <= end; i++)
        {
            if(!received[i])
            {
                if(mode == 1)
                {
                    printf("\nGo-Back-N: Retransmitting from frame %d\n", i);

                    for(int j = i; j <= end; j++)
                    {
                        frame = j;

                        sendto(s, &frame, sizeof(frame), 0,
                               (struct sockaddr *)&server, len);

                        recvfrom(s, &ack, sizeof(ack), 0,
                                 (struct sockaddr *)&server, &len);

                        received[j] = 1;
                        printf("Frame %d retransmitted, ACK received\n", j);
                    }

                    break;
                }
                else
                {
                    printf("\nSelective Repeat: Retransmitting frame %d\n", i);

                    frame = i;

                    sendto(s, &frame, sizeof(frame), 0,
                           (struct sockaddr *)&server, len);

                    recvfrom(s, &ack, sizeof(ack), 0,
                             (struct sockaddr *)&server, &len);

                    received[i] = 1;
                    printf("Frame %d retransmitted, ACK received\n", i);
                }
            }
        }
    }

    printf("\nAll frames transmitted successfully!\n");

    close(s);
    return 0;
}
