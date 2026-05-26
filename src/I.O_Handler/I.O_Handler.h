#ifndef I_O_HANDLER_H
#define I_O_HANDLER_H

#define HEAP 1
#define TMP_file 2
#define FORCE_HEAP 3

extern int fd_original_file;
extern int fd_tmp_file;

int open_file(const char *filename);

int open_tmp_file();

int Spill_to_Disk(int fd_tmp_file, int low_offset, int top_offset);

int Spill_to_Heap(int low_offset, int top_offset);

int Obtein_OG_Data(int destination);

int Update_OG_file(int destination, int low_offset, int top_offset)

#endif // I_O_HANDLER_H