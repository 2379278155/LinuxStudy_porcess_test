#include <stdio.h>
#include <errno.h>

int main(int argc, char const *argv[])
{
    fopen("bucunzai.txt","r");
    perror("这道题我不会做");
    return 0;
}
