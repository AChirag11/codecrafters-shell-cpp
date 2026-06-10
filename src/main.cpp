//Self Defined Constants
#ifdef _WIN32
constexpr char PATH_LIST_SEPARATOR =';';
#else
constexpr char  PATH_LIST_SEPARATOR =':';
#endif

#include <iostream>
#include <string>
#include <array> 
#include <sstream>
#include <unistd.h> //access & X_OK , getcwd(),chdir()
//#include <filesystem> for current_path()
#include <vector>
#include <sys/wait.h> // For waitpid()
#include <limits.h> //PATH_MAX
#include <cstdlib> //getenv("HOME")

std::array<std::string,5> built_in_commands = {"exit","echo","type","pwd","cd"};
void typeCommanddef(const std::string& command,const std::array<std::string, 5>& built_in_commands){
    size_t pos = command.find(' ');
    if (pos == std::string::npos) return;

    std::string name = command.substr(pos + 1);
    name.erase(0, name.find_first_not_of(" "));

    for (const auto& cmd : built_in_commands) {
        if (cmd == name) {
            std::cout << name << " is a shell builtin" << std::endl;
            return;
        }
    }

    char* env = getenv("PATH");
    if (!env) {
        std::cout << name << ": not found" << std::endl;
        return;
    }

    std::string path(env);
    std::istringstream ss(path);
    std::string directory;

    while (getline(ss, directory, PATH_LIST_SEPARATOR)) {
        std::string full = directory + "/" + name;

        if (access(full.c_str(), X_OK) == 0) {
            std::cout << name << " is " << full << std::endl;
            return;
        }
    }

    std::cout << name << ": not found" << std::endl;
}
void executeExternal(const std::vector<std::string> &args) {
  pid_t pid = fork();

  if (pid == 0) {
    // Child process
    std::vector<char *> argv;

    for (const auto &arg : args) {
      argv.push_back(const_cast<char *>(arg.c_str()));
    }

    argv.push_back(nullptr);

    execvp(argv[0], argv.data()); //Execute program
  //EXECVP only returns on failure 
  std::cerr << args[0]<<": command not found" <<std::endl;
  exit(1);
}
  else if (pid >0){// Parent process
    waitpid(pid,nullptr,0);
  }else{
    perror("fork");
  }
};
void pwdCommand(){
  char cwd[PATH_MAX];
  if(getcwd(cwd,sizeof(cwd))!=nullptr){
    std::cout << cwd <<std::endl;
  }else{
    perror("getcwd");
  }
  // Better way =>>std::cout<< std::filesystem::current_path() <<std::endl;
}
void cdCommand(const std::string& path){
    std::string target = path;
    target.erase(0, target.find_first_not_of(" "));
    char* home = getenv("HOME");

    if (target.empty()) {
        if (home == nullptr) {
        std::cerr << "cd: " << path << ": No such file or directory" << std::endl;
        return;
        }
        target=home;
    }

    if (home != nullptr) {
        if (target == "~") {
            target = home;
        }
        else if (target.rfind("~/", 0) == 0) {
            target = std::string(home) + target.substr(1);
        }
    }

    if (chdir(target.c_str()) != 0) {
        std::cerr << "cd: " << path << ": No such file or directory" << std::endl;
    }
}

int main( int argc , char* argv[]) {

  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  // unitbuff ==> by default std cout is buffered ,this means cpp saves up text in temp(buffer) and prints when full or program ends 
  // When you add this line it turns off the dealy every character or string u send to std::cout is written immediately to terminal

  while (1){
  std::cout << "$ "; //Add $ dollar before 

  std::string command;// Declare string "command"
  std::getline(std::cin,command);// Wait for user to enter command and stores in "command" string.

   
    if (command=="exit"){
     break; // Exit
    }
    else if (command=="pwd"){
      pwdCommand();
    }
    else if (command=="cd"){
      cdCommand("~");
    }
    else if (command.rfind("cd ",0)==0){
      cdCommand(command.substr(3));
    }
    else if (command.rfind("echo ", 0) == 0){ //remember extra space in "echo "
      //Echo Command 
      std::cout << command.substr(5) << std::endl;
      // output ->  after 5th string char "echo "(......)
    }
    else if (command.rfind("type ",0) == 0){//type gives description
      std::string name= command.substr(5);
      name.erase(0, name.find_first_not_of(" "));
      typeCommanddef("type " + name, built_in_commands);  }
    else {
      std::istringstream iss(command);
    std::vector<std::string> args;
    std::string token;

    while (iss >> token) {
        args.push_back(token);
    }

    if (!args.empty()) {
        executeExternal(args);
    }
    }
  }
}
