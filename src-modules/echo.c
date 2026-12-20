#include <stdio.h>

int main(int argc, char *argv[])
{
  if(argc==1){
    printf("\n");
    goto ret;
  }

  for(int i=1;i<argc;++i){
    printf("%s ", argv[i]);
  }

  printf("\n");
  goto ret;

  ret: return 0;
}

