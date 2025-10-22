#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <climits>
typedef std::string str;

class RPN
{
    private:
        std::vector<long> stack_;
        long result;
    public:
        RPN();
        ~RPN();
        RPN(RPN const& o);
        RPN& operator=(RPN const& o);
        int mainFunc(const str& s);
        std::vector<str> split(str const& s, char delimiter);
        int inputParse(std::vector<str> &p);
};

#endif