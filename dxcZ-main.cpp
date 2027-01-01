#include <iostream>
#include <string>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <sstream>
#include "./header/defines.h"
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <limits.h>

void find_command(const std::vector<std::string> &args, const std::string &data_file, const std::string &run_path);

std::string resolve_path(const std::string &run_path, const std::string &exec_path)
{
  if(!exec_path.empty() && exec_path[0]=='/'){
    return exec_path;
  }
  if(exec_path.rfind("./", 0)==0){
    return run_path+"/"+exec_path.substr(2);
  }

  return run_path+"/"+exec_path;
}

std::string get_executable_dir()
{
  char p_buf[PATH_MAX];
  ssize_t len = readlink("/proc/self/exe", p_buf, sizeof(p_buf) - 1);
  if(len != -1){
    p_buf[len] = '\0';
    std::string path(p_buf);
    size_t pos = path.find_last_of('/');
    if(pos != std::string::npos){
      return path.substr(0, pos);
    }
  }

  return ".";
}

int do_command(const std::vector<std::string> &args)
{
  if(args.empty()) return -1;

  std::vector<char*>c_args;
  for(size_t i=0;i<args.size();++i){
    c_args.push_back(const_cast<char*>(args[i].c_str()));
  }

  c_args.push_back(0);

  pid_t pid = fork();
  if(pid == -1){
    perror("fork failed");
    return -1;
  }
  else if(pid == 0){
    execvp(c_args[0], c_args.data());
    perror("execvp failed");
    _exit(127);
  }
  else{
    int status;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status): -1;
  }
}

bool file_exists(const std::string &path)
{
  struct stat buffer;
  return (stat(path.c_str(), &buffer) == 0);
}

int init_command_system(const std::string &data_path)
{
  std::ifstream file(data_path);

  if(!file.is_open()){
    std::cerr<<"[Init Error] Command data file not found:"<<data_path<<"\n";
    return -1;
  }

  std::string line;
  int line_num = 0;
  int error_count = 0;

  std::cout<<"[Init Info] Initializing command system......\n";

  while(std::getline(file, line)){
    line_num++;
    if(line.empty()||line[0]=='#') continue;
    std::istringstream iss(line);
    std::string cmd_name;
    std::string exec_path;

    iss>>cmd_name>>exec_path;

    if(exec_path.empty()){
      std::cerr<<" -> [Warning] Line "<<line_num
               <<": Command '"<<cmd_name<<"' is missing an executable path.\n";
      error_count++;
      continue;
    }
    if(cmd_name.empty()){
      std::cerr<<" -> [Warning] Line"<<line_num
               <<": Missing command name(key).\n";
      error_count++;
      continue;
    }
    if(!exec_path.empty() && !file_exists(exec_path)){
      std::cerr<<" -> [Warning] Line"<<line_num
               <<": Command '"<<cmd_name<<"' points to a non-existent file"<<"('"<<exec_path<<"').\n";
      error_count++;
      continue;
    }

    std::cout<<" -> [OK] Registered: "<<cmd_name<<"\n";
  }
  file.close();
  
  std::cerr<<"[Info] Init finished with"<<error_count<<" configuration error(s).\n";

  return 0;
}

void list_commands(const std::string &data_file)
{
  std::ifstream file(data_file);
  if(!file.is_open()){
    std::cerr<<"[ERROR] CANNOT OPEN COMMAND DATA FILE: "<<data_file<<"\n";
    return;
  }

  std::cout<<"Built-in commands: exit, clear, version(ver), cd, commands\n";
  std::cout<<"Configured commands: \n";
  
  std::string line;
  while(std::getline(file, line)){
    if(line.empty() || line[0]=='#') continue;

    std::istringstream iss(line);
    std::string cmd_name;
    std::string exec_path;

    if(iss >> cmd_name >> exec_path){
      std::cout<<"  "<<cmd_name<<"\n";
    }
  }
}

int getConfigClr(int &r1, int &g1, int &b1, int &r2, int &g2, int &b2, std::string &config_file_path)
{
  // read config
  std::ifstream config_file(config_file_path);
  if(!config_file.is_open()){return 1;}

  std::string line;
  int line_num = 0;
  while(std::getline(config_file, line)){
    if(line.empty()||line[0]=='#') continue;
    std::istringstream iss(line);
    struct Clr
    {
      std::string clr_name;
      std::string value1;
      std::string value2;
      std::string value3;
    };
    Clr clr;
    iss>>clr.clr_name>>clr.value1>>clr.value2>>clr.value3;
    if(clr.clr_name == "a"){
      if(!(std::stoi(clr.value1)<=255 && std::stoi(clr.value1)>=0)){
        return 1;
      }
      if(!(std::stoi(clr.value2)<=255 && std::stoi(clr.value2)>=0)){
        return 1;
      }
      if(!(std::stoi(clr.value3)<=255 && std::stoi(clr.value3)>=0)){
        return 1;
      }
      r1 = std::stoi(clr.value1);
      g1 = std::stoi(clr.value2);
      b1 = std::stoi(clr.value3);
    }
    if(clr.clr_name == "b"){
      if(!(std::stoi(clr.value1)<=255 && std::stoi(clr.value1)>=0)){
        return 1;
      }
      if(!(std::stoi(clr.value2)<=255 && std::stoi(clr.value2)>=0)){
        return 1;
      }
      if(!(std::stoi(clr.value3)<=255 && std::stoi(clr.value3)>=0)){
        return 1;
      }
      r2 = std::stoi(clr.value1);
      g2 = std::stoi(clr.value2);
      b2 = std::stoi(clr.value3);
    }
    if(clr.clr_name == "def" || clr.clr_name == "deflaut"){
      return 0;
    }
  }

  return 0;
}

int getConfig(std::string &config_file_path)
{
  std::ifstream config_file(config_file_path);
  if(!config_file.is_open()){
    return 1;
  }

  return 0;
}

int getConfigOfMsgForEnter(std::string &config_file_path)
{
  std::ifstream config_file(config_file_path);
  if(!config_file.is_open()){return 1;}

  std::string line;
  int line_num = 0;
  while(std::getline(config_file, line)){
    if(line.empty()||line[0]=='#') continue;
    std::istringstream iss(line);
    struct Config
    {
      std::string config_name;
      std::string config_value;
    };
    Config config;
    iss>>config.config_name>>config.config_value;
    if(config.config_name == "hello-str"){
      if(config.config_value[config.config_value.length()] != '\n'){  
        printf("%s\n", config.config_value.c_str());
        return 0;
      }
      else{
        printf("%s", config.config_value.c_str());
        return 0;
      }
    }
  }

  return 0;
}

int main(void)
{
  static const std::string path = get_executable_dir()+" -> ";

  std::string command = "";
  int running = 1;
  
  std::string run_path = get_executable_dir();
  std::string input = "";
  std::string data_file = run_path+"/data/command.data";
  std::string config_file = run_path+"/data/config.data";
  if(init_command_system(run_path+"/data/command.data")){return 1;}
  if(getConfig(config_file)){
    printf("cannot read config.data file!\n");
  }
  getConfigOfMsgForEnter(config_file);
  while(running){
    char *cwd = getcwd(NULL, 0);
    std::string cit = "";
    if(!cwd)
      cit = std::string("(")+std::string("?")+std::string(") >");
    else
      cit = std::string("(")+cwd+std::string(") >");

    int r1 = 155, g1 = 47, b1 = 75; // default
    int r2 = 227, g2 = 194, b2 = 199; // default
    if(getConfigClr(r1, g1, b1, r2, g2, b2, config_file)){
      printf("Waring: fail to read config color!\n");
    }
    for(int i=0;i<cit.length();i++){
      float t = (float) i/cit.length();
      int r = (1-t)*r1 + t*r2;
      int g = (1-t)*g1 + t*g2;
      int b = (1-t)*b1 + t*b2;
      printf("\033[38;2;%d;%d;%dm%c", r, g, b, cit[i]);
    }
    
    if(!std::getline(std::cin, input)) break;
    if(input.empty()) continue;
    if(input == "exit") break;
    if(input == "clear"){
      std::cout<<"\033[2J\033[H"<<std::flush;
      continue;
    }
    if(input == "version" || input == "ver"){std::cout<<VERSION<<"\n"; continue;}
    if(input == "commands"){list_commands(data_file);continue;}
    if(input == "reload-commands" || input == "_rs"){init_command_system(run_path+"/data/command.data");continue;}

    std::vector<std::string> args;
    std::stringstream ss(input);
    std::string word;
    while(ss>>word){
      args.push_back(word);
    }
    if(!args.empty()){
      if(args[0] == "cd"){
        if(args.size() > 2){
          std::cerr<<"Usage: cd [dir]\n";
        }
        else{
          const char *target = NULL;

          if(args.size() == 1){
            target = std::getenv("HOME");
            if(target == NULL){
              std::cerr<<"cd: HOME is not set\n";
              continue;
            }
          }
          else{
            target = args[1].c_str();
          }

          if(chdir(target) != 0){
            perror("cd");
          }
        }
        continue;
      }
      find_command(args, data_file, run_path);
    }
    free(cwd);
  }

  return 0;
}

void find_command(const std::vector<std::string> &args, const std::string &data_file, const std::string &run_path)
{
  if(args.empty()) return;
  
  std::ifstream file(data_file);

  if(!file.is_open()){
    std::cerr<<"[Error] Cannot open command data file: "<<data_file<<"\n";
    return;
  }
  std::string line;
  bool found = 0;
  
  while(std::getline(file, line)){
    if(line.empty() || line[0] == '#') continue;

    std::istringstream iss(line);
    std::string cmd_name;
    std::string exec_path;
    iss>>cmd_name>>exec_path;

    if(cmd_name == args[0]){
      found = 1;
      
      std::vector<std::string> exec_args;
      
      /*if(exec_path.rfind("./", 0) == 0){
        exec_args.push_back(run_path+"/"+exec_path.substr(2));
      }
      else{
        exec_args.push_back(exec_path);
      }*/

      exec_args.push_back(resolve_path(run_path, exec_path));

      for(size_t i=1;i<args.size();++i){
        exec_args.push_back(args[i]);
      }

      int ret = do_command(exec_args);

      if(ret != 0){
        std::cerr<<"[Error] Command failed with exit code: "<<ret<<"\n";
      }
      break;
    }
  }

  file.close();

  if(!found){
    std::cout<<"Unknown command: "<<args[0]<<"\n";
  }
}

