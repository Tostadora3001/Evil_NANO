#include <fcntl.h>
#include <unistd.h>

#include "I.O_Handler.h"
#include "../Useful/Useful.h"
#include "../Memory_Handler/Memory_Handler.h"
#include "../Memory_Handler/Structs/Structs.h"

int fd_original_file;
int fd_tmp_file;

extern struct Memory_Control MC;

int open_file(const char *filename){
    int f = open(filename, O_CREAT || __O_DIRECT || O_RDWR);
    if(f < 0) error_exit("Error: couldn't open or create the file\n", 2);

    return f;
}

int open_tmp_file(){
    int f = open("/tmp", O_TMPFILE | O_RDWR | O_EXCL, S_IRUSR | S_IWUSR);
    if(f < 0) error_exit("Error: couldn't create the tmp file\n", 2);

    return f;
}

int Spill_to_Disk(int low_offset, int top_offset){
    int e;
    int final_offset;

    e = lseek(fd_tmp_file, low_offset, SEEK_SET);
    if(e < 0) error_exit("Error: lseek on TMP_file failed\n", 2);

    if(top_offset < 0){
        e = write(fd_tmp_file, MC.Heap_Pointer, MC.current_size);
        if(e < 0) error_exit("Error: couldn't Spill to Disk. Write to TMP_file failed\n", 2);
        else final_offset = e;
    }
    else{
        int bytes_to_write = top_offset - low_offset;
        if(bytes_to_write <= 0) error_exit("Error: low_offset <= top_offset\n", 2);

        e = write(fd_tmp_file, MC.Heap_Pointer, bytes_to_write);
        if(e < 0) error_exit("Error: couldn't Spill to Disk. Write to TMP_file failed\n", 2);
        else final_offset = e;
    }

    e = lseek(fd_tmp_file, 0, SEEK_SET);
    if(e < 0) error_exit("Error: lseek on TMP_file failed\n", 2);

    //Returns the offset of the last written byte in the TMP_file
    return final_offset + low_offset;
}

int Spill_to_Heap(int low_offset, int top_offset){
    int e;
    int final_offset;

    e = lseek(fd_tmp_file, low_offset, SEEK_SET);
    if(e < 0) error_exit("Error: lseek on TMP_file failed\n", 2);

    if(top_offset < 0){
        e = read(fd_tmp_file, MC.Heap_Pointer, MC.current_size);
        if(e < 0) error_exit("Error: couldn't Spill to Disk. Write to TMP_file failed\n", 2);
        else final_offset = e;
    }
    else{
        int bytes_to_write = top_offset - low_offset;
        if(bytes_to_write <= 0) error_exit("Error: low_offset <= top_offset\n", 2);

        e = read(fd_tmp_file, MC.Heap_Pointer, bytes_to_write);
        if(e < 0) error_exit("Error: couldn't Spill to Disk. Write to TMP_file failed\n", 2);
        else final_offset = e;
    }

    e = lseek(fd_tmp_file, 0, SEEK_SET);
    if(e < 0) error_exit("Error: lseek on TMP_file failed\n", 2);

    //Returns the offset of the last written byte in the HEAP
    return final_offset;
}

int Obtain_OG_Data(int destination){
    int e;
    int OG_file_size;
    int final_offset;

    e = lseek(fd_original_file, 0, SEEK_END);
    if(e < 0) error_exit("Error: lseek on OG_file failed\n", 2);
    else OG_file_size = e;

    switch (destination){
        case HEAP:
            if(OG_file_size > MC.max_size) error_exit("Error: OG_file is too big for the HEAP\n", 2);

            e = read(fd_original_file, MC.Heap_Pointer, OG_file_size);
            if(e < 0) error_exit("Error: couldn't read from the OG_file\n", 2);
            final_offset = e;
            MC.current_size = e;

            break;

        case TMP_file:
            char* buff[PAGE_SIZE];
            final_offset = 0;

            for(int i = PAGE_SIZE; i < OG_file_size; i += PAGE_SIZE){
                e = read(fd_original_file, buff, PAGE_SIZE);
                if(e < 0) error_exit("Error: couldn't read from the OG_file\n", 2);

                e = write(fd_tmp_file, buff, e);
                if(e < 0) error_exit("Error: couldn't write to the TMP_file\n", 2);
                final_offset += e;
            }

            e = read(fd_original_file, buff, OG_file_size % PAGE_SIZE);
            if(e < 0) error_exit("Error: couldn't read from the OG_file\n", 2);
            e = write(fd_tmp_file, buff, e);
            if(e < 0) error_exit("Error: couldn't write to the TMP_file\n", 2);

            final_offset += e;
            break;

        case FORCE_HEAP:

            e = read(fd_original_file, MC.Heap_Pointer, MC.max_size);
            if(e < 0) error_exit("Error: couldn't read from the OG_file\n", 2);
            final_offset = e;
            MC.current_size = e;

            break;
    }

    e = lseek(fd_original_file, 0, SEEK_SET);
    if(e < 0) error_exit("Error: lseek on TMP_file failed\n", 2);

    return final_offset;
}

int Update_OG_file(int destination, int low_offset, int top_offset){

}
