#include <iostream>
#include <string>

int main() {
  

  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  // TODO: Uncomment the code below to pass the first stage
  while (true){
    std::cout << "$ ";

    std::string command;
    std::string text;

    std::getline(std::cin, command, ' ');
    std::getline(std::cin, text);

    if(command == "exit"){ 
      break;
    }
    if(command == "echo"){
      std::cout << text << std::endl;
    }else{   
      std::cout << command << ": command not found" << std::endl;
    }
  }
}
