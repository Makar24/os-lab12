#include "common.h"

int main(int argc, char *argv[])
{
    int writefd;
    char buff[MAX_BUFF];
    const char *client_id = (argc > 1) ? argv[1] : "1";

    printf("FIFO Client %s запущен...\n", client_id);

    if ((writefd = open(FIFO_NAME, O_WRONLY)) < 0)
    {
        fprintf(stderr, "%s: Невозможно открыть FIFO (%s)\n", __FILE__, strerror(errno));
        exit(-1);
    }

    for (int i = 1; i <= 5; i++)
    {
        time_t now = time(NULL);
        int msglen = snprintf(buff, MAX_BUFF, "[Клиент %s | сообщение %d] %s", client_id, i, ctime(&now));

        if (write(writefd, buff, msglen) != msglen)
        {
            fprintf(stderr, "%s: Ошибка записи в FIFO (%s)\n", __FILE__, strerror(errno));
            close(writefd);
            exit(-2);
        }
        sleep(5);
    }

    close(writefd);
    printf("FIFO Client %s завершил работу.\n", client_id);
    return 0;
}
EOF
