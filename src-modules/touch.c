#include <stdio.h>

int main(int argc, char *argv[])
{
  if(argc == 1){
    fprintf(stderr, "Useage: touch [file1]...\n");
    return 1;
  }

  int status = 0;

  for(int i=1;i<argc;i++){
    const char *path = argv[i];
    FILE *fp = fopen(path, "a");
    if(fp == NULL){
      perror(path);
      status = 1;
      continue;
    }

    if(fclose(fp)!=0){
      perror(path);
      status = 1;
    }
  }

  return status;
}

