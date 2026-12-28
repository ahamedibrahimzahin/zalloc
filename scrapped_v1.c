// FAAAAHHHHHHH i have to scratch all ts



// #include<stdio.h>
// #include<unistd.h>
// #include<stdbool.h>

// typedef struct chunk_data{
//     int size;
//     int is_empty;
//     struct chunk_data *next;
// }chunk_data;

// //head node of the free chunk list 
// static chunk_data *free_head;


// //this function does the system call and asks for pages from the kernel
// void *ask_for_new_pages(int total_pages){
    
//     void *new=sbrk(total_pages);                 //linux system call
//     return new;                                  //return the pointer of the first byte of the page
// }

// void divide_large_chunk(chunk_data *head, int asked_bytes){
    
//     head->size=16+asked_bytes;
//     head->next=NULL;
//     head->is_empty=0;

//     int left_over_bytes=((chunk_data*)head)->size+16;

//     if(left_over_bytes>16){
//         chunk_data *new_node_of_free_list=(chunk_data*)((unsigned char*)head+head->size);
//         new_node_of_free_list->is_empty=1;
//         new_node_of_free_list->size=left_over_bytes;
//         new_node_of_free_list->next=NULL;
        
//         if(!free_head)free_head=new_node_of_free_list;
//         else{
//             new_node_of_free_list->next=free_head;
//             free_head=new_node_of_free_list;
//         }
//     }
//     return;
// }

// void *create_new_chunks(int asked_bytes){

//     //if the linked list of free chunks is empty
//     if(!free_head){
//         int total_pages=((asked_bytes+4095)>>12)<<12;//1 page from kernel in 4096 bytes, so rounding up
//         void *new=ask_for_new_pages(total_pages);

//         // *(int*)new=asked_bytes+16;
//         // *((void**)new+sizeof(int))=NULL;
//         // *((int*)new+(sizeof(int)+sizeof(int*))/sizeof(int))=0;     //hall of shitty ideas
        
//         divide_large_chunk(new, asked_bytes);

//         return ((unsigned char*)new+16);
//     }

//     //if the linked list of free chunks is not empty
//     else{
//         //if the free list head big enough
//         if((asked_bytes+16)<=free_head->size){
            
//             divide_large_chunk(free_head, asked_bytes);

//             return ((unsigned char*)free_head+16);
//         }

//         //goes through free list to find chunks big enough
//         chunk_data *temp=free_head;
//         while(temp->next){

//             if(temp->next->size>=asked_bytes){
//                 divide_large_chunk(temp->next, asked_bytes);
//                 temp->next=temp->next->next;
//                 return ((unsigned char*)temp->next+16);
//             }
//             temp=temp->next;
//         } 
//         //if no free chunks in the free list wasnt big enough
//         int total_pages=((asked_bytes+4095)>>12)<<12;
//         void *new=ask_for_new_pages(total_pages);
//         divide_large_chunk(new, asked_bytes);
//         return ((unsigned char*)new+16);
//     }
// }


// void *zalloc(int asked_bytes){
//     //rounding the asked bytes to a multiple of 16
//     asked_bytes=((asked_bytes+15)>>4)<<4;
//     if((asked_bytes+16)>(128*1024)){
//         printf("Ram Saltman took all the ram :'( (option for large allocations (128kb<) isnt added yet)\n");
//         return NULL;
//     }

//     void *new=create_new_chunks(asked_bytes);

    

//     return new;
// }

// void zree(void *pointer){
    
// }