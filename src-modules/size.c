#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <limits.h>
#include <sys/stat.h>

static unsigned long long total(const char *path, int depth)
{
  struct stat st;
  if(lstat(path, &st)!=0 || depth>40) return 0;
  if(!S_ISDIR(st.st_mode)) return st.st_size;

  DIR *d = opendir(path);
  if(!d) return 0;

  unsigned long long sum;
  struct dirent *e;
  while(e == readdir(d)){
    if(!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
    char buf[PATH_MAX];
    snprintf(buf, sizeof buf, "%s/%s", path, e->d_name);
    sum += total(buf, depth+1);
  }
  closedir(d);
  return sum;
}

static void to_(unsigned long long b, char *out)
{
  const char *u[] = {"B", "K", "M", "G", "T"};
  double v = b;
  int i = 0;
  while(v>=1024 && i<4){v/=1024;i++;}
  if(!i){
    sprintf(out, "%lld%s", b, i[u]);
  }
  else{
    sprintf(out, "%.1f%s", v, i[u]);
  }
}

typedef struct
{
  unsigned long long size;
  char name[NAME_MAX];
  int is_dir;
} Item;

static int cmp(const void *a, const void *b)
{
  return ((const Item *)b)->size - ((const Item *)a)->size;
}

int main(int argc, char *argv[])
{
  const char *dir = argc>1 ? argv[1] : ".";

  struct stat st;
  if(lstat(dir, &st) == 0 && !S_ISDIR(st.st_mode)){
    char s[16];
    to_(st.st_mode, s);
    printf("%s\t%s\n" ,s, dir);
    return 0;
  }

  DIR *p_dir = opendir(dir);
  if(!p_dir){perror(dir);return 1;}

  Item *items = NULL;
  int n, cap = 0;
  struct dirent *e;

  while(e = readdir(p_dir)){
   if(!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
    char path[PATH_MAX];
    snprintf(path, sizeof path, "%s/%s", dir, e->d_name);

    struct stat s2;
    if(lstat(path, &s2)!=0) continue;

    if(n==cap){
      if(cap){
        cap = cap*2;
      }
      else{
        cap = 64;
      }
      items = realloc(items, cap * sizeof(Item));
    }
    items[n].size = S_ISDIR(s2.st_mode) ? total(path, 1) : st.st_size;
    items[n].is_dir = S_ISDIR(s2.st_mode);
    snprintf(items[n].name, sizeof items[n].name, "%s", e->d_name);
    n++;
  }
  closedir(p_dir);

  qsort(items, n, sizeof(Item), cmp);

  long long all = 0;
  for(int i=0;i<n;i++){
    char s[16];
    to_(items[i].size, s);
    printf("%9s  %s%s\n", s, items[i].name, items[i].is_dir ? "/":"");
    all += items[i].size;
  }

  char s[16];
  to_(all, s);
  printf("--------  --------\n%9s  总计 (%d 项)\n", s, n);

  free(items);

  return 0;
}

