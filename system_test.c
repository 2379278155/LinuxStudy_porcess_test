#include <stdio.h>
#include <stdlib.h>

int main(int argc, char const *argv[])
{
    while(system("ping -c 20 www.baidu.com"));
    return 0;
}
