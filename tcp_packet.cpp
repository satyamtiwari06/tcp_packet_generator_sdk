#include "tcp_packet.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <netinet/ip.h>

static int raw_socket_fd = -1;

bool initSocket()
{
    raw_socket_fd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (raw_socket_fd < 0)
    {
        perror("Socket creation failed");
        return false;
    }
    int opt = 1;
    if (setsockopt(raw_socket_fd, IPPROTO_IP, IP_HDRINCL, &opt, sizeof(opt)) < 0)
    {
        perror("Error in setsockopt");
        return false;
    }
    return true;
}

bool buildAndSendPacket(const char *src_ip, const char *dst_ip, int src_port, int dst_port, uint8_t flags)
{
    char buffer[4096];
    memset(buffer, 0, sizeof(buffer));

    struct iphdr *iph = (struct iphdr *)buffer;
    struct tcphdr *tcph = (struct tcphdr *)(buffer + sizeof(struct iphdr));

    // Fill IP Header
    iph->ihl = 5;
    iph->version = 4;
    iph->tos = 0;
    iph->tot_len = sizeof(struct iphdr) + sizeof(struct tcphdr);
    iph->id = htons(54321);
    iph->ttl = 255;
    iph->protocol = IPPROTO_TCP;
    iph->saddr = inet_addr(src_ip);
    iph->daddr = inet_addr(dst_ip);

    // Fill TCP Header
    tcph->source = htons(src_port);
    tcph->dest = htons(dst_port);
    tcph->seq = htonl(1105024978);
    tcph->ack_seq = 0;
    tcph->doff = 5;
    tcph->fin = (flags & 0x01);
    tcph->syn = (flags & 0x02) >> 1;
    tcph->rst = 0;
    tcph->psh = 0;
    tcph->ack = 0;
    tcph->urg = 0;
    tcph->window = htons(14600);
    tcph->check = 0; // checksum left as 0 for simplicity

    // Destination info
    struct sockaddr_in dest;
    dest.sin_family = AF_INET;
    dest.sin_port = htons(dst_port);
    dest.sin_addr.s_addr = inet_addr(dst_ip);

    // Send the packet
    if (sendto(raw_socket_fd, buffer, iph->tot_len, 0,
               (struct sockaddr *)&dest, sizeof(dest)) < 0)
    {
        perror("sendto failed");
        return false;
    }

    printf("[INFO] Raw TCP packet sent\n");
    return true;
}

void closeSocket()
{
    if (raw_socket_fd >= 0)
    {
        close(raw_socket_fd);
    }
}
