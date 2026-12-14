#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>
#include<string.h>
#include<time.h>
#include<fcntl.h>

#define WELCOME "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define PROMPT "enseash"
#define READ_ERROR "Read failed.\n"
#define FORK_ERROR "Fork failed.\n" 
#define EXEC_ERROR "Execution failed.\n"
#define BYE_BYE "Bye bye.\n"

#define BUFFER 1024
#define SMALL_BUFFER 512
#define NS_PER_SEC   1000000000L
#define NS_PER_MS 1000000000L
#define MAX_ARGS 100
#define STDOUT_ERROR "Redirection failed.\n"
#define MISSING_FILE_ERROR "Please provide the redirection file.\n"
#define FILE_ERROR "Cannot open file.\n"
#define PIPE_IN "pipein"
#define PIPE_OUT "pipeout"
#define PIPE_ERROR "Pipe failed.\n"    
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
void split_command(char*str_buffer,char * args[]){
    //p_position is a pointer used by strtok_r to remember where it left off
    char *tokens,*p_position;
    int i=0;
    //in the first call strtok_r finds the first characters in str_buffer before the delimiter and stores them in tokens
    tokens = strtok_r(str_buffer," ",&p_position);
    while(i<=MAX_ARGS && tokens!=NULL){
      args[i] = tokens;
      i++;
    //in the loop strtok_r no longer needs the initial string, it uses the p_position of the first character of the string to find the next token
      tokens = strtok_r(NULL," ",&p_position);
    }
    args[i] = NULL;
    
}

void handle_redirections(char *args[]){
  int i=0,int_dup;
  int fd;
  
  while(i<=MAX_ARGS && args[i]!=NULL){
// Output redirection
     if(strcmp(args[i],">")==0){
      if(args[i+1] != NULL){
        fd = open(args[i+1],O_WRONLY|O_CREAT,S_IRUSR|S_IWUSR);
        if(fd == -1){
          display_message(FILE_ERROR);
          exit(0);
        }else{
          int_dup = dup2(fd,STDOUT_FILENO);
          close(fd);
        }
      }else{
        display_message(MISSING_FILE_ERROR);
      }
      break;
     }
// Input redirection     
     else if (strcmp(args[i],"<")==0){
        if(args[i+1] != NULL){
        fd = open(args[i+1],O_RDONLY);
        if(fd == -1){
          display_message(FILE_ERROR);
          exit(0);
        }else{        
         int_dup = dup2(fd,STDIN_FILENO);
         close(fd);
        } 
      }else{
        display_message(MISSING_FILE_ERROR);
      }
      break;
    }else{
      i++; 
    }

}
// if there is no redirection there's nothing to replace 
if(args[i] ==NULL || args[i+1] == NULL){
  return;
}
// Remove the operator and the file name
  int j=i;
  while(args[j+2]!=NULL){
    args[j]=args[j+2];
    j++;
  }
  args[j]=NULL;
}

int find_pipe(char *args[]){
  int i = 0;
  while(args[i]!=NULL){
    if (strcmp(args[i],"|")==0){
      return i;
    }
    i++;
  }
 return -1;
}

int execute_pipe(char * args1[], char* args2[]){
  int fd[2];
  int status1, status2;
  int pid1, pid2;
  if(pipe(fd)==-1){
    display_message(PIPE_ERROR);
    return -1;
  }
  
  pid1 = fork();
  
  if(pid1 == -1){
    close(fd[0]);
    close(fd[1]);
    display_message(FORK_ERROR);
    return -1;
  } else if(pid1 == 0){
      
    dup2(fd[1], STDOUT_FILENO);
    close(fd[0]);
    close(fd[1]);
    handle_redirections(args1);  
    execvp(args1[0],args1);
    display_message(EXEC_ERROR);
    exit(0);
  }
  
  pid2 = fork();
  
  if(pid2 == -1){
    close(fd[0]);
    close(fd[1]);
    waitpid(pid1,&status1,0);
    display_message(FORK_ERROR);
    return -1;
  } else if(pid2 == 0){
    dup2(fd[0], STDIN_FILENO);
    close(fd[0]);
    close(fd[1]);
    handle_redirections(args2);  
    execvp(args1[0],args2);
    display_message(EXEC_ERROR);
    exit(0);
  }
  
  close(fd[0]);
  close(fd[1]);
  waitpid(pid1,&status1,0);
  if(waitpid(pid2,&status2,0) == -1){
    return -1;
  }
  return status2;
}

void execute_command(char*command,char* process_status, int size){
    struct timespec start, end;
    char * args[MAX_ARGS];
  long elapsed_time;
  int pipe_position;
  clock_gettime(CLOCK_MONOTONIC, &start);
  split_command(command,args);
    pipe_position = find_pipe(args);
    if(pipe_position != -1){
      args[pipe_position] = NULL;
        int status = execute_pipe(args,&args[pipe_position+1]); 
    }else{
    int pid = fork();
  if(pid == -1){
    display_message(FORK_ERROR);
    return;
  }else if(pid == 0){
    
    handle_redirections(args);
    execvp(args[0], args);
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
  

}



int main(int argc, char * argv[]){
  char command[BUFFER], args[BUFFER];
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
