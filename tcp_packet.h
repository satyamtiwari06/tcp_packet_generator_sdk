#ifndef TCP_PACKET_H
#define TCP_PACKET_H

#include <stdint.h>
#include <vector>

bool initSocket();
bool buildAndSendPacket(const char *src_ip, const char *dst_ip, int src_port, int dst_port, uint8_t flags);
void closeSocket();

#endif
