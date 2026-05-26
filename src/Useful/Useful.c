#include "Useful.h"

void error_exit(char *msg, int exit_code){
    write(2, msg, strlen(msg));
    exit(exit_code);
}

char* usage = "Usage\n";
void usage(){
    write(1, usage, strlen(usage));
    exit(1);
}