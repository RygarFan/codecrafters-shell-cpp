#ifndef  TYPE_HPP
#define TYPE_HPP

#include <iostream>
#include <string>
#include <cstdlib>
#include <filesystem>
#include <unordered_set>

#include "files.hpp"

void type(const std::string& subcommand){

  std::unordered_set<std::string> commands = {
    "echo",
    "exit",
    "type",
    "pwd",
    "cd"
  };

  std::filesystem::path p = find_in_path(subcommand); 

  if (commands.find(subcommand) != commands.end()){
    std::cout << subcommand << " is a shell builtin\n";
  } else if (!p.empty()){
    std::cout << subcommand << " is " << p.string() << '\n';
  } else {
    std::cout << subcommand << ": not found" << '\n'; 
  }

}

#endif