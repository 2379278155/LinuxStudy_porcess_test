#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
int main(int argc, char const *argv[])
{
    printf("当前进程id为：%d\r\n",getpid());
    pid_t pid=fork();
    if(pid <0)
    {
        return -1;
    }else if(pid ==0)
    {
        printf("子进程id：%d，父进程id：%d\r\n",getpid(),getppid());
    }else
    {
        sleep(1);
        printf("子进程id：%d,父进程id：%d\r\n",pid,getpid());
    }
    return 0;
}
