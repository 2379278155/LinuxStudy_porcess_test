#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>

int main(int argc, char const *argv[])
{
    if(argc<2)
    {
        printf("参数不够\r\n");
        return 1;
    }
    printf("参数：%s,进程id：%d\r\n",argv[1],getpid());
    return 0;
}
