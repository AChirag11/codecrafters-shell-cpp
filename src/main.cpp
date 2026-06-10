#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  // unitbuff ==> by default std cout is buffered , this means cpp saves up text in temp(buffer) and prints when full or program ends 
  // When you add this line 6 it turns off the dealy every character or string u send to std::cout is written immediately to terminal
  // TODO: Uncomment the code below to pass the first stage

  while (1){
  std::cout << "$ "; //Add $ dollar before 

  std::string command;// Declare string "command"
  std::getline(std::cin,command);// Wait for user to enter command and stores in "command" string.

  //Exit
    if (command=="exit"){
     break; // Exit
   }
    else if (command.substr(0,5) =="echo"){
      //Echo Command 
      std::cout <<  
      command.substr(5) // output ->  after 5th string char "echo "(......)
      << std::endl;
    }
    else{std::cout << command <<": command not found"<< std::endl;} 

      std::cout << command <<": command not found"<< std::endl;

    }
  }
