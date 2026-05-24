#include <iostream>
#include <string>


void type(std::string subcommand){

  if (subcommand == "echo"){
    std::cout << "echo is a shell builtin\n";
  }else if (subcommand == "exit"){
    std::cout << "exit is a shell builtin\n";
  }else{
    std::cout << subcommand << ": command not found" << std::endl; 
  }

}

int main() {
  

  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  // TODO: Uncomment the code below to pass the first stage
  while (true){
    std::cout << "$ ";

    std::string command;

    std::getline(std::cin, command);

    if(command == "exit"){ 
      break;
    }
    if(command.substr(0, 5) == "echo "){
      std::cout << command.substr(5) << std::endl;
    }else if (command.substr(0,5) == "type "){
      type(command.substr(5));
    }
    else{   
      std::cout << command << ": command not found" << std::endl;
    }
  }
}
