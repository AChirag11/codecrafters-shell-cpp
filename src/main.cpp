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
#include <unistd.h> //access & X_OK 
 
void typeCommanddef(std::string command ,const std::array<std::string,10> &built_in_commands){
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
int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  // unitbuff ==> by default std cout is buffered ,this means cpp saves up text in temp(buffer) and prints when full or program ends 
  // When you add this line it turns off the dealy every character or string u send to std::cout is written immediately to terminal

  std::array<std::string,10> built_in_commands ={"exit","echo","type"};

  while (1){
  std::cout << "$ "; //Add $ dollar before 

  std::string command;// Declare string "command"
  std::getline(std::cin,command);// Wait for user to enter command and stores in "command" string.

   
    if (command=="exit"){
     break; // Exit
    }
    else if (command.substr(0, 5) == "echo "){ //remember extra space in "echo "
      //Echo Command 
      std::cout << command.substr(5) << std::endl;
      // output ->  after 5th string char "echo "(......)
    }
    else if (command.substr(0, 4) == "type"){//type gives description
      typeCommanddef(command, built_in_commands);
    }
     else{
      std::cout << command <<": command not found"<< std::endl;
    } 
  }
}
