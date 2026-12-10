#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

static const char *p_quote_table[] = {
  "求知若饥，虚心若愚。 -- Steve Jobs",
  "我们讨论的是世界是否按我们的愿望存在。 -- Albert Einstein",
  "一个人的价值，在于他贡献了什么，而不在于他取得了什么。 -- Albert Einstein",
  "唯一真正的智慧，是知道自己一无所知。 -- Socrates",
  "未经审视的人生不值得过。 -- Socrates",
  "我们无法解决问题，却用解决问题的同一层次的思维。 -- Albert Einstein",
  "想象力比知识更重要。 -- Albert Einstein",
  "简单是终极的复杂。 -- Leonardo da Vinci",
  "生活就像骑自行车，要想保持平衡就得不断前行。 -- Albert Einstein",
  "路漫漫其修远兮，吾将上下而求索。 -- 屈原",
  "天行健，君子以自强不息。 -- 周易",
  "不积跬步，无以至千里。 -- 荀子",
  "纸上得来终觉浅，绝知此事要躬行。 -- 陆游",
  "业精于勤，荒于嬉；行成于思，毁于随。 -- 韩愈",
  "博观而约取，厚积而薄发。 -- 苏轼",
  "世界上只有一种真正的英雄主义，那就是认清生活的真相后依然热爱生活。 -- Romain Rolland",
  "过去都是假的，回忆是一条没有归途的路。 -- Gabriel Garcia Marquez",
  "一个人的真正伟大之处，就在于他能够认识到自己的渺小。 -- Johann Wolfgang von Goethe",
  "代码是写给人读的，只是顺便让机器执行。 -- Harold Abelson",
  "过早优化是万恶之源。 -- Donald Knuth",
  NULL
};

static size_t quote_count(void)
{
  size_t n = 0;
  while(p_quote_table[n] != NULL){
    n++;
  }
  return n;
}

static const char *quote_pick(unsigned int seed)
{
  size_t n = quote_count();
  srand(seed);
  return p_quote_table[(unsigned int)rand() % n];
}

static void print_quote(const char *p_quote)
{
  printf("\033[0;37m%s\033[0m\n", p_quote);
}

static void list_all(void)
{
  size_t n = quote_count();
  for(size_t i=0;i<n;i++){
    printf("%*zu  ", 2, i+1);
    print_quote(p_quote_table[i]);
  }
}

static void usage(const char *p_name)
{
  printf("Useage: %s [num]\n", p_name);
  printf("      : %s -l\n", p_name);
}

int main(int argc, char *argv[])
{
  unsigned int seed = (unsigned int)time(NULL) ^ (unsigned int)getpid();

  if(argc == 1){
    print_quote(quote_pick(seed));
    return 0;
  }

  if(strcmp(argv[1], "-l") == 0){
    list_all();
    return 0;
  }

  if(strcmp(argv[1], "-h") == 0){
    usage(argv[0]);
    return 0;
  }

  char *p_end;
  long num = strtol(argv[1], &p_end, 10);
  if(*p_end != '\0' || num < 1){
    fprintf(stderr, "%s is not a positive number\n", argv[1]);
    return 1;
  }

  for(long i=0;i<num;i++){
    print_quote(quote_pick(seed + (unsigned int)i * 7919u));
  }

  return 0;
}
