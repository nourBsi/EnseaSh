#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>
#include<string.h>
#include<time.h>

#define WELCOME "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define PROMPT "enseash"
#define READ_ERROR "Read failed.\n"
#define FORK_ERROR "Fork failed.\n" 
#define EXEC_ERROR "Execution failed.\n"
#define BYE_BYE "Bye bye.\n"

#define BUFFER 1024
#define SMALL_BUFFER 512
#define NS_PER_SEC 1000000000L
#define NS_PER_MS 1000000000L


    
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

void execute_command(char*command,char* process_status, int size){
    struct timespec start, end;
  long elapsed_time;
  clock_gettime(CLOCK_MONOTONIC, &start);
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
    clock_gettime(CLOCK_MONOTONIC, &end);
    // Calculate execution time in milliseconds
    elapsed_time = ((end.tv_sec - start.tv_sec) * NS_PER_SEC + (end.tv_nsec - start.tv_nsec)) / NS_PER_MS;

    if(WIFEXITED(status)){
      snprintf(process_status,size,"enseash [exit:%d |%ldms ] %%",WEXITSTATUS(status),elapsed_time);
    }else if(WIFSIGNALED(status)){
      snprintf(process_status,size,"enseash [sig:%d | %ldms ] %%",WTERMSIG(status),elapsed_time);
    }else{
      snprintf(process_status,size,"%s",PROMPT);
    }
  }

}

int main(int argc, char * argv[]){
  char command[BUFFER];
  char process_status[SMALL_BUFFER];
  int read_command_int;
  display_message(WELCOME);
  snprintf(process_status,sizeof(process_status),"%s",PROMPT);
  while(1){
   display_message(process_status);
   read_command_int =read_command(command);

   if (strcmp(command,"exit")==0 || read_command_int ==   0){
    break;
   }
    // when nothing is written the shell waits for a new command
   else if(strlen(command)!=0){
    execute_command(command,process_status,sizeof(process_status));   
   } 
  }
  display_message(BYE_BYE);
}
