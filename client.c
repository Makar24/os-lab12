#include "common.h"

int main(void)
{
    char buf[MAX_BUFF];
    char msg[MAX_BUFF];
    struct sockaddr_un serv_addr;
    struct sockaddr_un clnt_addr;
    int sockfd;
    socklen_t saddrlen;
    socklen_t caddrlen;
    int msglen;
    ssize_t n;
    pid_t pid = getpid();

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sun_family = AF_UNIX;
    strcpy(serv_addr.sun_path, SOCKET_NAME);
    saddrlen = sizeof(serv_addr.sun_family) + strlen(serv_addr.sun_path);

    memset(&clnt_addr, 0, sizeof(clnt_addr));
    clnt_addr.sun_family = AF_UNIX;
    snprintf(clnt_addr.sun_path, sizeof(clnt_addr.sun_path), "/tmp/clnt.%d", pid);
    unlink(clnt_addr.sun_path);
    caddrlen = sizeof(clnt_addr.sun_family) + strlen(clnt_addr.sun_path);

    if ((sockfd = socket(AF_UNIX, SOCK_DGRAM, 0)) < 0)
    {
        fprintf(stderr, "%s: Невозможно создать сокет (%s)\n", __FILE__, strerror(errno));
        exit(-1);
    }

    if (bind(sockfd, (struct sockaddr *)&clnt_addr, caddrlen) < 0)
    {
        fprintf(stderr, "%s: Ошибка связывания сокета с адресом (%s)\n", __FILE__, strerror(errno));
        exit(-2);
    }

    msglen = snprintf(msg, MAX_BUFF, "Hello Server from Client [PID %d]!", pid);
    if (sendto(sockfd, msg, msglen, 0, (struct sockaddr *)&serv_addr, saddrlen) != msglen)
    {
        fprintf(stderr, "%s: Ошибка передачи (%s)\n", __FILE__, strerror(errno));
        exit(-3);
    }

    memset(buf, 0, MAX_BUFF);
    if ((n = recvfrom(sockfd, buf, MAX_BUFF - 1, 0, NULL, NULL)) < 0)
    {
        fprintf(stderr, "%s: Ошибка приема (%s)\n", __FILE__, strerror(errno));
        exit(-4);
    }

    printf("Client [PID %d] получил ответ: %s\n", pid, buf);

    close(sockfd);
    unlink(clnt_addr.sun_path);
    return 0;
}
EOF
