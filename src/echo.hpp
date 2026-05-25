#ifndef ECHO_HPP
#define ECHO_HPP

#include <iostream>
#include <string>
#include <sstream>

std::string collapse_spaces(const std::string& string){
    std::string result;

    bool previous_space = false;
    bool in_quotes = false;
    bool in_double_quotes = false;
    bool escaping = false;

    for (char c : string) {
        if (c == ' ') {
            if (!previous_space || in_quotes || in_double_quotes || escaping){
                result += c;
            }

            escaping = false;
            previous_space = true;
        } else {
            if (c == '\''){

                if (in_quotes) {
                    in_quotes = false;
                } else if (in_double_quotes || escaping) {
                    result += c;
                    in_quotes = false;
                } else {
                    in_quotes = true;
                }

            }else if (c == '\"') {

                if (in_quotes || escaping) {
                    result += c;
                    in_double_quotes = false;
                } else if (in_double_quotes) {
                    in_double_quotes = false;
                } 
                else {
                    in_double_quotes = true;
                }

            } else if (c == '\\') {

                if (escaping || in_quotes) {
                    result += c;
                } else {
                    escaping = true;
                    previous_space = false;
                    continue;
                }

            } else if (c == '$' || c == '`'){
                if (in_double_quotes && escaping) {
                    result += c;
                }
            } else {
                if (escaping && in_double_quotes){
                    result += '\\';
                }
                result += c;
            }

            escaping = false;
            previous_space = false;
        }
    }

    return result;
}

void echo(const std::string& subcommand){

    std::cout << collapse_spaces(subcommand) << '\n';

}

#endif