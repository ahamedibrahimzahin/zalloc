#include<stdio.h>
#include<unistd.h>
#include "zalloc.h"
#include<stdint.h>
#include<limits.h>
#include<stdlib.h>
#include<string.h>
void fuck_glibc_buffers(int n){
    char a[10];
    int b=snprintf(a, 10, "%d\n", n);
    write(1, a, b);
    return;
}

int main(){
    int *new=zalloc(sizeof(int)*4);
    
    for (int i = 0; i < 4; i++)
    {
        new[i]=i;
    }
    for (int i = 0; i < 4; i++)
    {
        fuck_glibc_buffers(new[i]);
    }
    int *new2=zalloc(sizeof(int)*8);
    
    for (int i = 0; i < 8; i++)
    {
        new2[i]=i*i;
    }
    for (int i = 0; i < 8; i++)
    {
        fuck_glibc_buffers(new2[i]);
    }

    zalloc(128*1024);
    return 0;
}
