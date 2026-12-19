#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <limits.h>
#include <sys/stat.h>

static unsigned long long total(const char *path, int depth)
{
  struct stat st;
  if(lstat(path,&st)!=0 || depth>40) return 0;
  if(!S_ISDIR(st.st_mode)) return st.st_size;

  DIR *d = opendir(path);
  if(!d) return 0;

  unsigned long long sum = 0;
  struct dirent *e;
  while((e = readdir(d))){
    if(!strcmp(e->d_name,".") || !strcmp(e->d_name,"..")) continue;
    char buf[PATH_MAX];
    snprintf(buf,sizeof buf,"%s/%s",path,e->d_name);
    sum += total(buf,depth+1);
  }
  closedir(d);
  return sum;
}

static void to_(unsigned long long b, char *out, size_t cap)
{
  const char *u[] = {"B","K","M","G","T"};
  int i = 0;
  unsigned long long den = 1;
  while(b/den >= 1024 && i<4){ den *= 1024; i++; }

  if(!i){
    snprintf(out,cap,"%llu%s",b,i[u]);
    return;
  }

  unsigned long long q = b / den;
  unsigned long long r = b % den;
  unsigned long long t = q*10 + (r*10 + den - 1)/den;
  if(t%10==0) snprintf(out,cap,"%llu%s",t/10,i[u]);
  else snprintf(out,cap,"%llu.%llu%s",t/10,t%10,i[u]);
}

typedef struct
{
  unsigned long long size;
  char name[NAME_MAX];
  int is_dir;
} Item;

static int cmp(const void *a, const void *b)
{
  unsigned long long x = ((const Item *)a)->size;
  unsigned long long y = ((const Item *)b)->size;
  if(x>y) return -1;
  if(x<y) return 1;
  return 0;
}

int main(int argc, char *argv[])
{
  const char *dir = argc>1 ? argv[1] : ".";

  struct stat st;
  if(lstat(dir,&st)==0 && !S_ISDIR(st.st_mode)){
    char s[64];
    to_(st.st_size,s,sizeof s);
    printf("%s\t%s\n",s,dir);
    return 0;
  }

  DIR *p_dir = opendir(dir);
  if(!p_dir){perror(dir);return 1;}

  Item *items = NULL;
  int n = 0, cap = 0;
  struct dirent *e;
  char path[PATH_MAX];

  while((e = readdir(p_dir))){
    if(!strcmp(e->d_name,".") || !strcmp(e->d_name,"..")) continue;
    snprintf(path,sizeof path,"%s/%s",dir,e->d_name);

    struct stat s2;
    if(lstat(path,&s2)!=0) continue;

    if(n==cap){
      cap = cap ? cap*2 : 64;
      Item *tmp = realloc(items,cap*sizeof(Item));
      if(!tmp){perror("realloc");free(items);closedir(p_dir);return 1;}
      items = tmp;
    }
    items[n].size = S_ISDIR(s2.st_mode) ? total(path,1) : s2.st_size;
    items[n].is_dir = S_ISDIR(s2.st_mode);
    snprintf(items[n].name,sizeof items[n].name,"%s",e->d_name);
    n++;
  }
  closedir(p_dir);

  qsort(items,n,sizeof(Item),cmp);

  unsigned long long all = 0;
  for(int i=0;i<n;i++){
    char s[64];
    to_(items[i].size,s,sizeof s);
    printf("%9s  %s%s\n",s,items[i].name,items[i].is_dir ? "/" : "");
    all += items[i].size;
  }

  char s[64];
  to_(all,s,sizeof s);
  printf("--------  --------\n%9s  总计 (%d 项)\n",s,n);

  free(items);
  return 0;
}
