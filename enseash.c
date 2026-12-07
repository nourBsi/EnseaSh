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
#define BYE_BYE "Bye bye.\n"
void display_message(const char * prompt){
   int int_write;
   int_write = write(STDOUT_FILENO,prompt, strlen(prompt));
   if(int_write == -1){
    exit(0);
   }
}

int read_command(char*str_buffer){
  int int_read;
  int_read = read(STDIN_FILENO, str_buffer,BUFFER-1);
  if(int_read==-1){
    display_message(READ_ERROR);
    exit(0);
  }
  str_buffer[int_read-1] ='\0';
  return int_read;
}

void execute_command(char*command){
  int pid = fork();
  
  if(pid == -1){
    display_message(FORK_ERROR);
    return;
  }else if(pid == 0){
    execlp(command, command,(char *) NULL);
    display_message(EXEC_ERROR);
    exit(0);  
  }else{
    int status;
    wait(&status);
  }
}

int main(int argc, char * argv[]){
  char command[BUFFER];
  int read_command_int;
  display_message(WELCOME);
  while(1){
   display_message(PROMPT);
   read_command_int =read_command(command);

   if (strcmp(command,"exit")==0 || read_command_int == 0){
    break;
   }
    // when nothing is written the shell waits for a new command
   else if(strlen(command)!=0){
    execute_command(command);   
   } 
  }
  display_message(BYE_BYE);
}
