#ifndef MEMORY_HANDLER_H
#define MEMORY_HANDLER_H

#define PAGE_SIZE 4096

extern struct Memory_Control MC;

void Book_Heap(int size);

void Reshape_Heap(int new_size);

void Free_Heap();

#endif