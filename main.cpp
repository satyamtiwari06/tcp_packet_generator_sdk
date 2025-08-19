#include "tcp_packet.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc < 5)
    {
        printf("Usage: %s <src_ip> <dst_ip> <src_port> <dst_port>\n", argv[0]);
        return -1;
    }

    const char *src_ip = argv[1];
    const char *dst_ip = argv[2];
    int src_port = atoi(argv[3]);
    int dst_port = atoi(argv[4]);

    if (!initSocket())
    {
        printf("Socket init failed\n");
        return -1;
    }

    uint8_t syn_flag = 0x02; // SYN
    if (!buildAndSendPacket(src_ip, dst_ip, src_port, dst_port, syn_flag))
    {
        printf("Packet send failed\n");
        closeSocket();
        return -1;
    }

    closeSocket();
    return 0;
}
