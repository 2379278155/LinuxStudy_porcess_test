#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char const *argv[])
{
    struct mq_attr attr;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = 100;
    attr.mq_flags = 0;
    attr.mq_curmsgs = 0;
    // 当然这里也可以使用数组来进行参数的一个传递
    char *mq_name = "/father_son_mq";

    mqd_t mqdes = mq_open(mq_name, O_RDWR | O_CREAT, 0664, &attr);

    if (mqdes == (mqd_t)-1)
    {
        perror("mq_open");
        exit(EXIT_FAILURE);
    }
    pid_t pid = fork();
    if (pid < 0)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid == 0) // fork()返回0，代表当前是子进程
    {
        // 子进程  等待接收消息队列中的信息
        char read_buf[100];        // 定义100字节的缓冲区，存接收到的消息
        struct timespec time_info; // 高精度时间结构体，用于设置超时时间

        // 循环10次，每次尝试接收一条消息
        for (size_t i = 0; i < 10; i++)
        {
            // 清空接收数据的缓冲区
            memset(read_buf, 0, 100);

            // 设置接收数据的等待时间（核心：15秒超时）
            clock_gettime(0, &time_info);
            time_info.tv_sec += 15;

            // 接收消息队列的数据  打印到控制台
            if (mq_timedreceive(mqdes, read_buf, 100, NULL, &time_info) == -1)
            {
                perror("mq_timedreceive");
            }
            printf("子进程接收到数据:%s\n", read_buf);
        }
    }
    else
    { // fork()返回子进程PID，代表当前是父进程
        // 父进程  发送消息到消息队列中
        char send_buf[100];        // 定义100字节的发送缓冲区
        struct timespec time_info; // 高精度时间结构体，设置发送超时时间

        // 循环10次，每次发送一条消息
        for (size_t i = 0; i < 10; i++)
        {
            // 清空处理buf
            memset(send_buf, 0, 100);
            // 拼接要发送的消息内容
            sprintf(send_buf, "父进程的第%d次发送消息\n", (int)(i + 1));
            // 获取当前的具体时间
            clock_gettime(0, &time_info);
            // 设置发送超时截止时间：当前时间+5秒
            time_info.tv_sec += 5;
            // 发送消息到队列
            if (mq_timedsend(mqdes, send_buf, strlen(send_buf), 0, &time_info) == -1)
            {
                perror("mq_timedsend");
            }
            printf("父进程发送一条消息,休眠1s\n");
            // 休眠1秒，控制发送频率
            sleep(1);
        }
    }
    close(mqdes);
    if (pid > 0)
    {
        mq_unlink(mq_name);
    }
    return 0;
}
