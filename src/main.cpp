#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  // unitbuff ==> by default std cout is buffered , this means cpp saves up text in temp(buffer) and prints when full or program ends 
  // When you add this line 6 it turns off the dealy every character or string u send to std::cout is written immediately to terminal
  // TODO: Uncomment the code below to pass the first stage
  std::cout << "$ ";
}
