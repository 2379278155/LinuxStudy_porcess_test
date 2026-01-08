#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char const *argv[])
{
    char buf;
    if(argc<2)
    {
        fprintf(stderr,"%s参数出错",argv[0]);
        exit(EXIT_FAILURE);
    }
    int pipefd[2];
    if(pipe(pipefd)==-1)
    {
        perror("创建管道失败");
        exit(EXIT_FAILURE);
    }
    pid_t pid=fork();
    if(pid==-1)
    {
        printf("创建子进程失败");
        exit(EXIT_FAILURE);
    }
    if(pid==0)
    {
        close(pipefd[1]);
        char str[100]={0};
        sprintf(str,"新学员%d受到邀请",getpid());
        write(STDOUT_FILENO,str,strlen(str));
        while(read(pipefd[0],&buf,1)>0)
        {
            write(STDOUT_FILENO,&buf,1);
        }
        write(STDOUT_FILENO,"\n",1);
        close(pipefd[0]);
        _exit(EXIT_SUCCESS);
    }else
    {
        close(pipefd[0]);
        printf("老学员%d发出邀请\n",getpid());
        write(pipefd[1],argv[1],strlen(argv[1]));
        close(pipefd[1]);
        waitpid(pid,NULL,0);
        exit(EXIT_SUCCESS);
    }
    return 0;
}
