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

void typeCommanddef(std::string command ,  std::array<std::string,5> built_in_commands ={"exit","echo","type","pwd","cd"}){
 bool found =false;
 int size = built_in_commands.size();
 for (int i=0;i< size ;i++){
   if(built_in_commands[i]==command.substr(5)){
    found=true;//Found the command
    std::cout<< command.substr(5) << " is a shell builtin" <<std::endl;
    break;
   }
 }
 //When searching in builtin functions not present ,then 
 if (found == false){
  std::string path=getenv("PATH");
  std::istringstream ss(path);// path "/usr/local/bin" combine std::istringstream with std::getline to split the string by a specific delimiter character.
  std::string directory;//PATH
  while (getline(ss,directory,':')){
    std::string path_complete =directory + "/"+ command.substr(5);
    if (!access(path_complete.c_str(),X_OK)){
      std::cout << command.substr(5) <<" is "<< path_complete <<std::endl;
      return;
    }
  }
    std::cout<< command.substr(5) <<": not found"<< std::endl;
 }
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
  std::string target=path;
  char* home= getenv("HOME");

  if (home !=nullptr && target.empty() && target =="~"){
      target=std::string(home)+target.substr(1);
  }
  if(chdir(target.c_str())!=0){
    std::cerr<<"cd: " <<path <<": No such file or directory"<<std::endl;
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
      typeCommanddef(command, built_in_commands);
    }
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
