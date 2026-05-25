#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <filesystem>

bool is_executable(const std::filesystem::path& p){
  std::error_code ec;

  auto perms = std::filesystem::status(p, ec).permissions();

  if(ec || !std::filesystem::exists(p)) return false;

  return (perms & std::filesystem::perms::owner_exec) != std::filesystem::perms::none ||
    (perms & std::filesystem::perms::group_exec) != std::filesystem::perms::none ||
    (perms & std::filesystem::perms::others_exec) != std::filesystem::perms::none;
}

std::filesystem::path find_in_path(const std::string& command){
  const char* path_env = std::getenv("PATH");

  if (!path_env) return {};

  std::stringstream ss(path_env);
  std::string dir;

  while(std::getline(ss, dir, ':')){
    std::filesystem::path full = std::filesystem::path(dir) / command;

    if (std::filesystem::exists(full) && is_executable(full)){
      return full;
    }
  }

  return {};
}

void type(std::string subcommand){


  bool builtin = (subcommand == "echo") ||(subcommand == "exit") 
    || (subcommand == "type");

  std::filesystem::path p = find_in_path(subcommand); 

  if (builtin){
    std::cout << subcommand << " is a shell builtin\n";
  }else if (!p.empty()){
    std::cout << subcommand << " is " << p.string() << std::endl;
  }else{
    std::cout << subcommand << ": not found" << std::endl; 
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
    }else{
      std::string command_name;
      std::stringstream ss(command);
      std::getline(ss, command_name, ' ');

      std::filesystem::path p = find_in_path(command_name);
      
      if (!p.empty()){
        std::string rest;
        std::getline(ss, rest);
        std::string execution = p.string() + " " + rest;
        std::system(execution.c_str());
      }else{
        std::cout << command << ": command not found" << std::endl;
      }      
    }
  }
}
