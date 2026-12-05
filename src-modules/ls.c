#define _XOPEN_SOURCE 700

#include <stdio.h>
#include <dirent.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>

static int list_directory(const char *path, int show_header)
{
  DIR *dir = opendir(path);
  if(dir == NULL){
    perror(path);
    return 1;
  }

  if(show_header){
    printf("%s:\n", path);
  }

  struct dirent *entry;
  while((entry = readdir(dir)) != NULL){
    if(strcmp(entry->d_name, ".")==0 || strcmp(entry->d_name, "..")==0){
      continue;
    }

    struct stat st;
    if(fstatat(dirfd(dir), entry->d_name, &st, 0)==0 && S_ISDIR(st.st_mode)){
      printf("\033[1;34m%s\033[0m/\n", entry->d_name);
    }
    else{
      printf("\033[0;37m%s\033[0m\n", entry->d_name);
    }
  }

  closedir(dir);
  return 0;
}

int main(int argc, char *argv[])
{
  if(argc==1){
    return list_directory(".", 0);
  }

  int status = 0;

  for(int i=1;i<argc;i++){
    struct stat st;

    if(stat(argv[i], &st) != 0){
      perror(argv[i]);
      status = 1;
      continue;
    }

    if(S_ISDIR(st.st_mode)){
      if(i>1){
        putchar('\n');
      }
      if(list_directory(argv[i], argc > 2) != 0){
        status = 1;
      }
    }
    else{
      printf("%s\n", argv[i]);
    }
  }

  return status;
}

