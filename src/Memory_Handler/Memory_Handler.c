#include <stdlib.h>

#include "Memory_Handler.h"
#include "../Useful/Useful.h"
#include "Structs/Structs.h"

struct Memory_Control MC;

void Book_Heap(int size){
    int allign_size = (size / PAGE_SIZE) * PAGE_SIZE + PAGE_SIZE;

    int* p = malloc(allign_size);
    if(p == NULL) error_exit("Error: couldn't book Heap Memory\n", 2);

    MC.Heap_Pointer = p;
    MC.max_size = allign_size;
}

void Reshape_Heap(int new_size){
    int allign_new_size = (new_size / PAGE_SIZE) * PAGE_SIZE + PAGE_SIZE;

    int* p = realloc(MC.Heap_Pointer, allign_new_size);
    if(p == NULL) error_exit("Error: couldn't reshape the Heap Memory\n", 2);

    MC.Heap_Pointer = p;
    MC.max_size = allign_new_size;
}

void Free_Heap(){
    free(MC.Heap_Pointer);
}
