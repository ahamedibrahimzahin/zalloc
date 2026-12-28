#include<stdio.h>
#include<unistd.h>
#include<stdbool.h>

typedef struct chunk_data{
    int size;
    int prev_size;
    struct chunk_data *next;
}chunk_data;

typedef struct free_chunk_data{
    int size;
    int prev_size;
    struct free_chunk_data *next;
    struct free_chunk_data *prev;
}free_chunk_data;

//head node of the free chunk list 
static free_chunk_data *free_head;

static free_chunk_data *top_chunk_in_heap;

//this function does the system call and asks for pages from the kernel
void *ask_for_new_pages(int total_pages){
    
    void *new=sbrk(total_pages);                 //linux system call
    return new;                                  //return the pointer of the first byte of the page
}

void divide_large_chunk(chunk_data *head, int asked_bytes){
    int left_over_bytes=((chunk_data*)head)->size+16;

    head->size=16+asked_bytes;
    head->next=NULL;

    if(left_over_bytes>16){
        free_chunk_data *new_node_of_free_list=(free_chunk_data*)((unsigned char*)head+head->size);
        new_node_of_free_list->size=-left_over_bytes;
        new_node_of_free_list->next=NULL;
        new_node_of_free_list->prev_size=head->size;
        new_node_of_free_list->prev=NULL;
        
        if(!free_head)free_head=new_node_of_free_list;
        else{
            new_node_of_free_list->next=free_head;
            free_head->prev=new_node_of_free_list;
            free_head=new_node_of_free_list;
        }
    }
    return;
}

void *zalloc(int asked_bytes){
    //rounding the asked bytes to a multiple of 16
    asked_bytes=((asked_bytes+15)>>4)<<4;
    if((asked_bytes+16)>(128*1024)){
        printf("Ram Saltman took all the ram :'( (option for large allocations (128kb<) isnt added yet)\n");
        return NULL;
    }


    int bytes_rounded_by_page=((asked_bytes+4095)>>12)<<12;
    //if the linked list of free chunks is empty
    if(!free_head){
        chunk_data *new=ask_for_new_pages(bytes_rounded_by_page);

        divide_large_chunk(new, asked_bytes);
        if(top_chunk_in_heap)
            new->prev_size=(free_chunk_data *)new-top_chunk_in_heap;
        else
            new->prev_size=0; 
        top_chunk_in_heap=(free_chunk_data *)(((unsigned char *)new)+new->size);
        return ((unsigned char *)new+16);
    }

    //if the linked list of free chunks is not empty
    else{
        free_chunk_data *temp=free_head;
        if(free_head->size>=asked_bytes+16){
            free_head=free_head->next;
            divide_large_chunk((chunk_data *)temp, asked_bytes);
            return ((unsigned char *)temp+16);
        }
        while(temp){
            if(temp->size>=asked_bytes+16){
                divide_large_chunk((chunk_data *)temp->next, asked_bytes);
                temp->next->prev=temp->prev;
                temp->prev->next=temp->next;
                return ((unsigned char*)temp+16);
            }
            temp=temp->next;
        }
        chunk_data *new=ask_for_new_pages(bytes_rounded_by_page-top_chunk_in_heap->size);

        divide_large_chunk((chunk_data *)top_chunk_in_heap, asked_bytes);
        if(top_chunk_in_heap->size<0){
            top_chunk_in_heap->next->prev=top_chunk_in_heap->prev;
            top_chunk_in_heap->prev->next=top_chunk_in_heap->next;
            top_chunk_in_heap=(free_chunk_data *)(((unsigned char *)new)+new->size);
        }
        return ((unsigned char *)new+16);
    }

}

// void zree(void *pointer){
//     free_chunk_data *delete_ts=(free_chunk_data *)((unsigned char *)pointer)-16;
//     delete_ts->next->prev=delete_ts->prev;
//     delete_ts->prev->next=delete_ts->next;
//     delete_ts->size*=-1;
//     return;
// }