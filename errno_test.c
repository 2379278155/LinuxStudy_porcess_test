#include <stdio.h>
#include <errno.h>

int main(int argc, char const *argv[])
{
    fopen("/opt","a+");
    printf("errno:%d",errno);
    perror("文件打开出问题");
    return 0;
}
