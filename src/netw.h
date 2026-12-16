#ifndef NICE_NETW_H
#define NICE_NETW_H

#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define DEFAULT_PORT 4178

// Array of null-byte separated IP addresses. Ends with \0\0
typedef struct in_addr* NetwNodes;
typedef int Socket;

static inline void intern_nc_send_broadcast(Socket sock, const char* msg, size_t msg_len, int* broadcast) {
    setsockopt(sock, SOL_SOCKET, SO_BROADCAST, broadcast, sizeof(*broadcast));

    struct sockaddr_in addr = {
        .sin_family=AF_INET,
        .sin_port=htons(DEFAULT_PORT),
        .sin_addr.s_addr=INADDR_BROADCAST
    };
    if (sendto(sock, msg, msg_len, 0,
               (struct sockaddr*)&addr, sizeof(addr)) < 0)
        return;
}

static inline void nc_send_broadcast(Socket sock, const char* msg) {
    int broadcast = 1;
    intern_nc_send_broadcast(sock, msg, strlen(msg), &broadcast);
}

static inline Socket nc_init_sock() {
    return socket(AF_INET, SOCK_DGRAM, 0);
}

#endif
