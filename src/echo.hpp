#ifndef ECHO_HPP
#define ECHO_HPP

#include <iostream>
#include <string>
#include <sstream>

std::string collapse_spaces(const std::string& string){
    std::string result;

    bool previous_space = false;

    for (char c : string) {
        if (c == ' ') {
            if (!previous_space){
                result += c;
            }

            previous_space = true;
        } else {
            result += c;
            previous_space = false;
        }
    }

    return result;
}

void echo(const std::string& subcommand){

    if (subcommand.substr(0, 1) == "'"){

        std::stringstream ss(subcommand.substr(1));
        std::string aux;
        std::getline(ss, aux, '\'');

        std::cout << aux << '\n';
    } else {
        std::string output = collapse_spaces(subcommand);

        std::cout << output << '\n';
        
    }

}

#endif