#include <stdio.h>
#include <stdlib.h>

int copyFile(char *inName, char *outName)
{
  FILE *p_inFile, *p_outFile;
  char s[256];
  
  if((p_inFile = fopen(inName, "r")) == NULL){
    printf("cannot open in file \n");
    goto fail;
  }

  if((p_outFile = fopen(outName, "w")) == NULL){
    printf("cannot create/write out file \n");
    goto fail;
  }

  while(fgets(s, 256, p_inFile)){
    fputs(s, p_outFile);
  }

  printf("copy end \n");
  fclose(p_inFile);
  fclose(p_outFile);
  goto noFail;

  fail: return 1;
  noFail: return 0;
}

int main(int argc, char *argv[])
{
  // cp inName outName
  // argv[0] argv[1] argv[2]
  // *default: outName = temp.cp

  if(argc==1){
    printf("Useage:  cp name1 name2 \n");
    return 1;
  }
  char *oNmae = argc==2 ? "temp.cp" : argv[2];
  if(copyFile(argv[1], oNmae)){
    printf("error! in copy \n");
    return 1;
  }

  return 0;
}

