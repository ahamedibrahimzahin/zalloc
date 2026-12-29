#include<stdio.h>
#include<unistd.h>
#include "zalloc.h"
void fuck_glibc_buffers(int n){
    char a[10];
    int b=snprintf(a, 10, "%d\n", n);
    write(1, a, b);
    return;
}

// int main(){
//     int *new=zalloc(sizeof(int)*4);
    
//     for (int i = 0; i < 4; i++)
//     {
//         new[i]=i;
//     }
//     for (int i = 0; i < 4; i++)
//     {
//         fuck_glibc_buffers(new[i]);
//     }
//     int *new2=zalloc(sizeof(int)*8);
    
//     for (int i = 0; i < 8; i++)
//     {
//         new2[i]=i*i;
//     }
//     for (int i = 0; i < 8; i++)
//     {
//         fuck_glibc_buffers(new2[i]);
//     }

//     zalloc(128*1024);
//     return 0;
// }

int main(void) {
    void *start = sbrk(0);
    void *p1 = zalloc(16);
    void *after_p1 = sbrk(0);
    void *p2 = zalloc(16);
    void *after_p2 = sbrk(0);

    printf("p1=%p, p2=%p\n", p1, p2);
    printf("heap grew on p1 by: %ld bytes\n", (char *)after_p1 - (char *)start);
    printf("heap grew on p2 by: %ld bytes\n", (char *)after_p2 - (char *)after_p1);
    return 0;
}