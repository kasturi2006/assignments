
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <net/ethernet.h>

#define SIZE 65536

int main()
{
    int sock, count = 0;
    unsigned char buffer[SIZE];

    struct ethhdr *eth;
    struct iphdr *ip;
    struct tcphdr *tcp;
    struct udphdr *udp;

    // Create raw socket to capture all Ethernet packets
    sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));

    if(sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    printf("Packet Analyzer Started...\n");
    printf("Capturing 10 packets...\n");

    // Capture 10 packets
    while(count < 10)
    {
        int n = recvfrom(sock, buffer, SIZE, 0, NULL, NULL);

        if(n < 0)
        {
            perror("Packet receiving failed");
            close(sock);
            return 1;
        }

        // Check Ethernet header length
        if(n < sizeof(struct ethhdr))
            continue;

        eth = (struct ethhdr *)buffer;

        printf("\n----------------------------------\n");
        printf("PACKET %d\n", count + 1);

        // Display Ethernet header
        printf("\nETHERNET HEADER\n");

        printf("Source MAC: %02X:%02X:%02X:%02X:%02X:%02X\n",
               eth->h_source[0], eth->h_source[1],
               eth->h_source[2], eth->h_source[3],
               eth->h_source[4], eth->h_source[5]);

        printf("Destination MAC: %02X:%02X:%02X:%02X:%02X:%02X\n",
               eth->h_dest[0], eth->h_dest[1],
               eth->h_dest[2], eth->h_dest[3],
               eth->h_dest[4], eth->h_dest[5]);

        printf("EtherType: 0x%04X\n", ntohs(eth->h_proto));

        // Check whether packet contains IPv4
        if(ntohs(eth->h_proto) != ETH_P_IP)
        {
            printf("Not an IPv4 packet\n");
            count++;
            continue;
        }

        // Locate IP header after Ethernet header
        if(n < sizeof(struct ethhdr) + sizeof(struct iphdr))
        {
            printf("Incomplete IP header\n");
            count++;
            continue;
        }

        ip = (struct iphdr *)(buffer + sizeof(struct ethhdr));

        int ip_len = ip->ihl * 4;

        if(ip->version != 4 || ip_len < 20 ||
           n < sizeof(struct ethhdr) + ip_len)
        {
            printf("Invalid IP header\n");
            count++;
            continue;
        }

        // Display IP header
        printf("\nIP HEADER\n");

        printf("Version: %d\n", ip->version);
        printf("Header Length: %d bytes\n", ip_len);
        printf("Total Length: %d bytes\n", ntohs(ip->tot_len));
        printf("TTL: %d\n", ip->ttl);

        printf("Source IP: %s\n",
               inet_ntoa(*(struct in_addr *)&ip->saddr));

        printf("Destination IP: %s\n",
               inet_ntoa(*(struct in_addr *)&ip->daddr));

        printf("Protocol: %d\n", ip->protocol);

        // Locate transport header after IP header
        int offset = sizeof(struct ethhdr) + ip_len;
        int remaining = n - offset;

        // Analyse TCP packet
        if(ip->protocol == IPPROTO_TCP)
        {
            printf("\nTCP HEADER\n");

            if(remaining < sizeof(struct tcphdr))
            {
                printf("Incomplete TCP header\n");
            }
            else
            {
                tcp = (struct tcphdr *)(buffer + offset);

                int tcp_len = tcp->doff * 4;

                if(tcp_len < 20 || remaining < tcp_len)
                {
                    printf("Invalid or incomplete TCP header\n");
                }
                else
                {
                    printf("Source Port: %d\n", ntohs(tcp->source));
                    printf("Destination Port: %d\n", ntohs(tcp->dest));
                    printf("Sequence Number: %u\n", ntohl(tcp->seq));
                    printf("Acknowledgement Number: %u\n", ntohl(tcp->ack_seq));
                    printf("Header Length: %d bytes\n", tcp_len);
                    printf("Window Size: %d\n", ntohs(tcp->window));
                }
            }
        }

        // Analyse UDP packet
        else if(ip->protocol == IPPROTO_UDP)
        {
            printf("\nUDP HEADER\n");

            if(remaining < sizeof(struct udphdr))
            {
                printf("Incomplete UDP header\n");
            }
            else
            {
                udp = (struct udphdr *)(buffer + offset);

                printf("Source Port: %d\n", ntohs(udp->source));
                printf("Destination Port: %d\n", ntohs(udp->dest));
                printf("UDP Length: %d bytes\n", ntohs(udp->len));
                printf("Checksum: %d\n", ntohs(udp->check));
            }
        }

        else
        {
            printf("\nOther IP Protocol\n");
        }

        count++;
    }

    close(sock);

    printf("\nPacket Analysis Completed.\n");

    return 0;
}
