#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
typedef std::string str;

class RPN
{
    private:
        
    public:
        int mainFunc(const str& s);
        std::vector<str> split(str const& s, char delimiter);
        int inputParse(std::vector<str> &p);

};

#endif