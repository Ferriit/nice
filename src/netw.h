#ifndef NICE_NETW_H
#define NICE_NETW_H

#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <errno.h>
#include <stdlib.h>

#define DEFAULT_PORT 4178

typedef uint32_t NodeID;
typedef uint32_t NetwError;

typedef struct {
    struct in_addr addr;
    NodeID id;
} NetwNode;

// 0 -> success, 1 -> Generic error, 2 -> No response
typedef struct {
    uint32_t    success;
    const char* data;
    size_t      len;
} NetwResp;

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

static inline Socket nc_init_sock(void) {
    Socket sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0)
        return -1;

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(DEFAULT_PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    int reuse = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEPORT, &reuse, sizeof(reuse));

    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sock);
        return -1;
    }

    return sock;
}

static inline NetwResp nc_check_broadcasts(Socket sock) {
    char buf[1024];

    struct sockaddr_in sender;
    socklen_t sender_len = sizeof(sender);
    
    char* buf_heap = (char*)malloc(sizeof(buf));
    if (buf_heap == NULL) {
        return (NetwResp) {
            .success=1,
            .data=NULL
        };
    }

    ssize_t n = recvfrom(
        sock,
        buf,
        sizeof(buf),
        MSG_DONTWAIT,
        (struct sockaddr*)&sender,
        &sender_len
    );

    if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
        free(buf_heap);
        return (NetwResp) {
            .success=2,
            .data=NULL
        };
    }

    memcpy(buf_heap, buf, n);

    return (NetwResp) {
        .success=0,
        .data=buf_heap,
        .len=(size_t)n
    };
}

#endif
