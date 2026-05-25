#include <iostream>
#include <sstream>
#include <string>
#include <filesystem>

#include "echo.hpp"
#include "type.hpp"
#include "files.hpp"

int main() {
  

  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  // TODO: Uncomment the code below to pass the first stage
  while (true){
    std::cout << "$ ";

    std::string command;

    std::getline(std::cin, command);

    if (command == "exit"){ 
      break;
    }
    if (command == "pwd") {

      std::cout << std::filesystem::current_path().string() << '\n';

    } else if (command.substr(0, 3) == "cd "){

      change_working_dir(command.substr(3));

    } else if (command.substr(0, 5) == "echo "){

      echo(command.substr(5));

    } else if (command.substr(0,5) == "type "){

      type(command.substr(5));

    } else {
      std::stringstream ss(command);
      std::string command_name;

      if (command.substr(0, 1) == "'"){
        command_name = collapse_spaces(command.substr(0, find_last_quote(command, '\'') + 1));
      } else if (command.substr(0, 1) == "\""){
        command_name = collapse_spaces(command.substr(0, find_last_quote(command, '\"') + 1));
      } else {
        std::getline(ss, command_name, ' ');
      }

      std::filesystem::path p = find_in_path(command_name);

      if (!p.empty()){

        std::system(command.c_str());

      } else {

        std::cout << command << ": command not found" << '\n';

      }      
    }
  }
}
