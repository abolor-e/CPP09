#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <cstdlib>
#include <vector>
#include <cctype>
#include <sstream>

typedef std::string str;

class BitcoinExchange
{
    private:
        std::map<int, float> DMap;
    public:
        BitcoinExchange();
        ~BitcoinExchange();
        BitcoinExchange(BitcoinExchange const &o);
        BitcoinExchange& operator=(BitcoinExchange const &o);

        int headFunc(const str& file);
        int parseDB();
        int* dateCheck(int arr[3], str& d);
        float exchange_rateCheck(str& e, int i);
        void createDBmap(std::map<int, float>& dataMap, int arr[3], float e);
        int parseInputFile(std::ifstream& file);
        int mapKeyFind(int *arr, str date, float exch);
};

#endif