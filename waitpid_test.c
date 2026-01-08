#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char const *argv[])
{
    printf("老学员在小区\r\n");
    pid_t pid = fork();
    if(pid<0)
    {
        perror("fork");
        return 1;
    }else if (pid ==0)
    {
        char *args[]={"/usr/bin/ping","-c","10","www.atguigu.com",NULL};
        char *envs[]={NULL};
        printf("新学员%d联系海哥10次\r\n",getpid());
        int exR=execve(args[0],args,envs);
        if(exR<0)
        {
            perror("execve");
            return -1;
        }
    }else
    {
        printf("老学员%d等待新学员%d联系\r\n",getpid(),pid);
        int subprocess_status;
        waitpid(pid,&subprocess_status,0);
    }
    printf("老学员等待新学员联系完成");
    return 0;
}
