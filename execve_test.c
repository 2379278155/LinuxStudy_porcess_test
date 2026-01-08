#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(int argc, char const *argv[])
{
    char *name ="bangzhang";
    printf("参数%s,进程id:%d\r\n",name,getpid());
    char *args[]={"/home/yangxiao/桌面/process_test",name,NULL};

    char *envs[]={"PATH=/home/yangxiao/.config/Code/User/globalStorage/github.copilot-chat/debugCommand:/home/yangxiao/.config/Code/User/globalStorage/github.copilot-chat/copilotCli:/home/yangxiao/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/snap/bin:/snap/bin",NULL};
    int re =execve("./erlou",args,envs);
    if (re ==-1)
    {
        printf("跳转错误\r\n");
        return -1;
    }
    return 0;
}
