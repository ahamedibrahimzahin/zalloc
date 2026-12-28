#include<stdio.h>
#include<unistd.h>
#include<stdbool.h>

typedef struct chunk_data{
    int size;
    struct chunk_data *next;
    int is_empty;
}chunk_data;

//head node of the free chunk list 
static chunk_data *free_head;

void add_free_chunk(){
    if(!free_head){

    }
}

//this function does the system call and asks for pages from the kernel
void *ask_for_new_pages(int total_pages){
    
    void *new=sbrk(total_pages);                 //linux system call
    return new;                                  //return the pointer of the first byte of the page
}

void *create_new_chunks(int asked_bytes){

    //if the linked list of free chunks is empty
    if(!free_head){
        int total_pages=((asked_bytes+4095)>>12)<<12;//1 page from kernel in 4096 bytes, so rounding up
        void *new=ask_for_new_pages(total_pages);

        // *(int*)new=asked_bytes+16;
        // *((void**)new+sizeof(int))=NULL;
        // *((int*)new+(sizeof(int)+sizeof(int*))/sizeof(int))=0;     //hall of shitty ideas
        there:
        chunk_data *better_way=new;
        better_way->is_empty=0;
        better_way->next=NULL;
        better_way->size=16+asked_bytes;
        
        //divides the chuck and puts the new empty chunk in the free chunk list's head
        int free_chunk_size=total_pages-asked_bytes-16;
        printf("total_pages and free_chunk_size: %d %d\n", total_pages, free_chunk_size);

        if((free_chunk_size)>16){
            chunk_data *head_of_free_list=(chunk_data*)((unsigned char*)new+better_way->size);
            head_of_free_list->is_empty=1;
            head_of_free_list->next=NULL;
            head_of_free_list->size=free_chunk_size;
            free_head=head_of_free_list;
        }
        printf("1st chunk head: %p/%d\n", new, new);
        printf("1st chunk size: %d\n", ((chunk_data*)new)->size);
        printf("free head size: %d\n", free_head->size);
        return ((unsigned char*)new+16);
    }

    //if the linked list of free chunks is not empty
    else{
        printf("size of free list head and free afte7979r dividing: %d %d\n", free_head->size, free_head->size);
        int free_head_size=free_head->size;
        chunk_data *temp=free_head;
        printf("free head size and temo size: %d %d\n", free_head->size, temp->size);
        if((asked_bytes+16)<=temp->size){
            //free_head=temp->next;
            
            temp->is_empty=0;
            temp->next=NULL;
            temp->size=16+asked_bytes;
            printf("size of free list head and free after dividing: %d %d\n", temp->size, free_head->size);
            //divides the chuck and puts the new empty chunk in the free chunk list's head
            int free_chunk_size=free_head_size-asked_bytes-16;
            
            if((free_chunk_size)>16){
                chunk_data *head_of_free_list=(chunk_data*)((unsigned char*)temp+temp->size);
                head_of_free_list->is_empty=1;
                head_of_free_list->next=NULL;
                head_of_free_list->size=free_chunk_size;
                free_head=head_of_free_list;
            }
            printf("size of free list head and free after dividing: %d %d\n", temp->size, free_chunk_size);
            printf("2st chunk head: %p/%d\n", temp, temp);
            printf("2st chunk size: %d\n", ((chunk_data*)temp)->size);
            return ((unsigned char*)temp+16);
        }
        
        
        while(temp){
            temp=temp->next;
        }

    }
}


void *zalloc(int asked_bytes){
    //rounding the asked bytes to a multiple of 16
    asked_bytes=((asked_bytes+15)>>4)<<4;

    void *new=create_new_chunks(asked_bytes);

    

    printf("free chunk head: %p/%d\n", free_head, free_head);
    printf("free chunk size: %d\n", free_head->size);
    return new;
}


//zalloc(8);