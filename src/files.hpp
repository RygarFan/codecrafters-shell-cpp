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
        
        std::filesystem::path pth(p);
        std::filesystem::current_path(pth);

    } catch (const std::filesystem::filesystem_error& e) {
        std::cout << "cd: " << p << ": No such file or directory\n";
    }
}

#endif