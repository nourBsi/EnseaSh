#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/stat.h>

#define PROMPT "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\nenseash%"

int main(int argc, char * argv[]){
  int int_write;
  int_write = write(STDOUT_FILENO,PROMPT, sizeof(PROMPT)-1);
  if(int_write == -1){
    exit(0);
  }

}
