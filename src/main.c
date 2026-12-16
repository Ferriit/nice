#include "netw.h"
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    Socket sock = nc_init_sock();
    if (sock == -1) {
        fprintf(stderr, "Failed to create sock");
        return 1;
    }

    nc_send_broadcast(sock, "Hello!");

    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);

    int c;
    while ((c = getchar()) != '\n') {
        NetwResp resp = nc_check_broadcasts(sock);
        if (resp.success != 0) {
            continue;
        }

        printf("%.*s\n", (int)resp.len, resp.data);
        free(resp.data);
    }

    return 0;
}
