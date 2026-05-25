#ifndef ECHO_HPP
#define ECHO_HPP

#include <iostream>
#include <string>
#include <sstream>

void echo(std::string subcommand){

    if (subcommand.substr(0, 1) == "'"){

        std::stringstream ss(subcommand.substr(1));
        std::string aux;
        std::getline(ss, aux, '\'');

        std::cout << aux << '\n';
    } else {

        std::cout << subcommand << '\n';
        
    }

}

#endif