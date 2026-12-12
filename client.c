#include "common.h"

int main(void)
{
    my_message_t message;
    key_t key;
    int msgid;
    int length;
    pid_t pid = getpid();

    printf("Message Queue Client [PID = %d] запущен...\n", pid);

    if ((key = ftok("server", 'A')) < 0)
    {
        fprintf(stderr, "%s: Невозможно получить ключ (%s)\n", __FILE__, strerror(errno));
        exit(-1);
    }

    if ((msgid = msgget(key, 0)) < 0)
    {
        fprintf(stderr, "%s: Невозможно получить доступ к очереди (%s)\n", __FILE__, strerror(errno));
        exit(-2);
    }

    message.mtype = (long)pid;
    length = snprintf(message.buff, MAXBUF, "Привет от клиента с PID %d!\n", pid);

    if (msgsnd(msgid, (void *)&message, length, 0) < 0)
    {
        fprintf(stderr, "%s: Ошибка записи сообщения в очередь (%s)\n", __FILE__, strerror(errno));
        exit(-3);
    }

    return 0;
}
EOF
