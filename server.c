
#include "common.h"

int main(void)
{
    int readfd;
    ssize_t n;
    char buff[MAX_BUFF];
    time_t start_time;

    printf("FIFO Server запущен (работает 30 сек)...\n");

    unlink(FIFO_NAME);
    if (mkfifo(FIFO_NAME, 0666) < 0)
    {
        fprintf(stderr, "%s: Невозможно создать FIFO (%s)\n", __FILE__, strerror(errno));
        exit(-1);
    }

    if ((readfd = open(FIFO_NAME, O_RDONLY | O_NONBLOCK)) < 0)
    {
        fprintf(stderr, "%s: Невозможно открыть FIFO (%s)\n", __FILE__, strerror(errno));
        exit(-2);
    }

    start_time = time(NULL);
    while (difftime(time(NULL), start_time) < 30.0)
    {
        n = read(readfd, buff, MAX_BUFF);
        if (n > 0)
        {
            if (write(1, buff, n) != n)
            {
                fprintf(stderr, "%s: Ошибка вывода (%s)\n", __FILE__, strerror(errno));
                exit(-3);
            }
        }
        usleep(100000);
    }

    printf("FIFO Server: прошло 30 секунд, завершение работы.\n");
    close(readfd);

    if (unlink(FIFO_NAME) < 0)
    {
        fprintf(stderr, "%s: Невозможно удалить FIFO (%s)\n", __FILE__, strerror(errno));
        exit(-4);
    }

    return 0;
}
EOF
