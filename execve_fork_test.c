#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>

int main(int argc, char const *argv[])
{
    char *name ="老学员";
    printf("%s%d在一楼精进\r\n",name,getpid());
    pid_t pid=fork();
    if(pid==-1)
    {
        printf("邀请新学员失败\r\n");
    }else if(pid==0)
    {
        char *newname="ergou";
        char *args[]={"./erlou",newname,NULL};
        char *envs[]={"/home/yangxiao/.vscode-server/data/User/globalStorage/github.copilot-chat/debugCommand:/home/yangxiao/.vscode-server/data/User/globalStorage/github.copilot-chat/copilotCli:/home/yangxiao/.vscode-server/cli/servers/Stable-994fd12f8d3a5aa16f17d42c041e5809167e845a/server/bin/remote-cli:/home/yangxiao/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/snap/bin",NULL};
        int re = execve("./erlou",args,envs);
        if(re==-1)
        {
            printf("新学员上二楼失败\r\n");
            return -1;
        }
    }else
    {
        printf("新学员pid:%d,老学员pid:%d\r\n",pid,getpid());
    }

    return 0;
}
