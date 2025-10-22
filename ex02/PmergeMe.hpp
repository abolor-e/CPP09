#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <string>
#include <iostream>
#include <list>
#include <deque>
#include <algorithm>
#include <sstream>
#include <cstdlib>
#include <cerrno>   // for errno
#include <climits>  // for LONG_MIN, LONG_MAX
#include <sys/time.h>
#include <iomanip>

typedef std::string str;

class PmergeMe
{
    private:
        std::list<int> lIntToken;
        std::deque<int> dIntToken;
    public:
        PmergeMe();
        ~PmergeMe();
        PmergeMe(PmergeMe const& o);
        PmergeMe& operator=(PmergeMe const& o);
        std::list<str> split(str const& s, char delimiter);
        int hybridSorter(str const& s);
        int parseTokens(std::list<str> &p);
        double getTime();
        std::list<int> algoList(std::list<int>& l);
        std::deque<int> algoDeque(std::deque<int>& d);

};

#endif