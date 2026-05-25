#ifndef FILES_HPP
#define FILES_HPP

#include <filesystem>
#include <cstdlib>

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

void change_working_dir(const std::string& p){
    try{

      std::string aux;
      if (p == "~") {

        aux = std::getenv("HOME");

      }else if (p.substr(0, 1) == "~"){

        aux = std::getenv("HOME") + p.substr(2);

      } else {
        aux = p;
      }
        
      std::filesystem::path pth(aux);
      std::filesystem::current_path(pth);

    } catch (const std::filesystem::filesystem_error& e) {
      std::cout << "cd: " << p << ": No such file or directory\n";
    }
}

int find_last_quote(const std::string& input, char quote){

  bool escaping = false;
  int i = 0;

  for (char c : input) {

    if (c == '\\' && !escaping) {
      escaping == true;
    } else if (c == '\"' && !escaping) {
      break;
    } else {
      escaping = false;
    }

    ++i;
  }

  return i;
}

#endif