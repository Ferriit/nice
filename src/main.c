#include "netw.h"
#include <stdio.h>

int main() {
    Socket sock = nc_init_sock();
    if (sock == -1) {
        fprintf(stderr, "Failed to create sock");
        return 1;
    }

    nc_send_broadcast(sock);

    return 0;
}
