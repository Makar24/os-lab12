#include "common.h"

int main(void)
{
    key_t key;
    my_message_t message;
    int msgid;
    ssize_t n;

    printf("Message Queue Server запущен...\n");

    if ((key = ftok("server", 'A')) < 0)
    {
        fprintf(stderr, "%s: Невозможно получить ключ (%s)\n", __FILE__, strerror(errno));
        exit(-1);
    }

    if ((msgid = msgget(key, PERM | IPC_CREAT)) < 0)
    {
        fprintf(stderr, "%s: Невозможно создать очередь (%s)\n", __FILE__, strerror(errno));
        exit(-1);
    }

    for (int i = 0; i < 3; i++)
    {
        n = msgrcv(msgid, &message, sizeof(message.buff), 0, 0);
        if (n < 0)
        {
            fprintf(stderr, "%s: Ошибка чтения сообщения (%s)\n", __FILE__, strerror(errno));
            exit(-2);
        }
        message.buff[n] = '\0';
        printf("Получено от клиента [PID = %ld]: %s", message.mtype, message.buff);
    }

    if (msgctl(msgid, IPC_RMID, 0) < 0)
    {
        fprintf(stderr, "%s: Ошибка удаления очереди (%s)\n", __FILE__, strerror(errno));
        exit(-3);
    }

    printf("Message Queue Server: все сообщения обработаны, очередь удалена.\n");
    return 0;
}
EOF
