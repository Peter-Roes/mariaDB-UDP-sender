
#include <mariadb/mysql.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

char *ip = "127.0.0.1";
int port = 9876;

int sockfd;
struct sockaddr_in addr;
socklen_t addr_size;

bool send_udp_init(UDF_INIT *initid, UDF_ARGS *args, char *message) {
    if (args->arg_count != 1) {
        strcpy(message, "send_udp() requires one argument");
        return 1;
    }
    if (args->arg_type[0] != STRING_RESULT) {
        strcpy(message, "send_udp() requires a send_udp as an argument");
        return 1;
    }
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&addr, '\0', sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip);
    strcpy(message, "send_udp() init finished without error");
    return 0;
}

void send_udp_deinit(UDF_INIT *initid) {
    // Cleanup if necessary
}

long send_udp(UDF_INIT *initid, UDF_ARGS *args, char *result, unsigned long *length, char *is_null, char *error) {
    const char *input = args->args[0];

    return sendto(sockfd, input ,strlen(input), 0, (struct sockaddr*)&addr, sizeof(addr));
}
