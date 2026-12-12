#include "common.h"

#define MESSAGE "Hello Client!!!"

int main(void)
{
    char buf[MAX_BUFF];
    struct sockaddr_un serv_addr;
    struct sockaddr_un clnt_addr;
    int sockfd;
    socklen_t saddrlen;
    socklen_t caddrlen;
    int msglen;

    printf("Unix Sockets Server запущен...\n");

    if ((sockfd = socket(AF_UNIX, SOCK_DGRAM, 0)) < 0)
    {
        fprintf(stderr, "%s: Невозможно создать сокет (%s)\n", __FILE__, strerror(errno));
        exit(-1);
    }

    unlink(SOCKET_NAME);
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sun_family = AF_UNIX;
    strcpy(serv_addr.sun_path, SOCKET_NAME);
    saddrlen = sizeof(serv_addr.sun_family) + strlen(serv_addr.sun_path);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, saddrlen) < 0)
    {
        fprintf(stderr, "%s: Ошибка связывания сокета с адресом (%s)\n", __FILE__, strerror(errno));
        exit(-2);
    }

    msglen = strlen(MESSAGE);
    for (int i = 0; i < 3; i++)
    {
        ssize_t n;
        memset(buf, 0, MAX_BUFF);
        caddrlen = sizeof(clnt_addr);

        n = recvfrom(sockfd, buf, MAX_BUFF - 1, 0, (struct sockaddr *)&clnt_addr, &caddrlen);
        if (n < 0)
        {
            fprintf(stderr, "%s: Ошибка приема (%s)\n", __FILE__, strerror(errno));
            exit(-3);
        }

        printf("Server получил: %s\n", buf);

        if (sendto(sockfd, MESSAGE, msglen, 0, (struct sockaddr *)&clnt_addr, caddrlen) != msglen)
        {
            fprintf(stderr, "%s: Ошибка передачи (%s)\n", __FILE__, strerror(errno));
            exit(-4);
        }
    }

    close(sockfd);
    unlink(SOCKET_NAME);
    printf("Unix Sockets Server: все 3 клиента обслужены, сокет удалён.\n");
    return 0;
}
EOF
