#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>
#include<string.h>

#define WELCOME "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define PROMPT "enseash%"
#define BUFFER 1024
#define READ_ERROR "Read failed.\n"
#define FORK_ERROR "Fork failed.\n"
#define EXEC_ERROR "Execution failed.\n"
void display_propmt(const char * prompt){
   int int_write;
   int_write = write(STDOUT_FILENO,prompt, strlen(prompt));
   if(int_write == -1){
    exit(0);
   }
}

void read_command(char*str_buffer){
  int int_read;
  int_read = read(STDIN_FILENO, str_buffer,BUFFER-1);
  if(int_read==-1){
    write(STDERR_FILENO,READ_ERROR,sizeof(FORK_ERROR)-1);
    exit(0);
  }
  str_buffer[int_read-1] ='\0';
}

void execute_command(char*command){
  int pid = fork();
  
  if(pid == -1){
    write(STDERR_FILENO,FORK_ERROR,sizeof(FORK_ERROR)-1);
    return;
  }else if(pid == 0){
    execlp(command, command,(char *) NULL);
    write(STDERR_FILENO, EXEC_ERROR,sizeof(EXEC_ERROR)-1);
  }else{
    int status;
    wait(&status);
  }
}

int main(int argc, char * argv[]){
  char command[BUFFER];
  display_propmt(WELCOME);
  while(1){
   display_propmt(PROMPT);
   read_command(command);
   // when nothing is written the shell waits for a new command
   if(strlen(command)!=0){
    execute_command(command);   
   }
  }
}
