#include "PmergeMe.hpp"

PmergeMe::PmergeMe()
{

}

PmergeMe::~PmergeMe()
{

}

PmergeMe::PmergeMe(PmergeMe const& o) : lIntToken(o.lIntToken), dIntToken(o.dIntToken)
{

}

PmergeMe& PmergeMe::operator=(PmergeMe const& o)
{
    if (this != &o)
    {
        lIntToken = o.lIntToken;
        dIntToken = o.dIntToken;
    }
    return *this;
}

std::list<str> PmergeMe::split(str const& s, char delimiter)
{
    std::list<str> tokens;
    std::istringstream ss(s);
    str piece;

    while (getline(ss, piece, delimiter))
    {
        tokens.push_back(piece);
    }
    return tokens;
}

bool string_to_long_positive(const std::string& s, int& result) 
{
    errno = 0;
    char* endptr = 0;
    const char* str = s.c_str();

    long value = std::strtol(str, &endptr, 10);

    if (endptr == str) 
        return false;
    if (*endptr != '\0')
        return false;
    if ((value == LONG_MAX || value == LONG_MIN) && errno == ERANGE) 
        return false;
    if (value < 0)
        return false;
    if (value < INT_MIN || value > INT_MAX)
        return false;

    result = static_cast<int>(value);
    return true;
}

int PmergeMe::parseTokens(std::list<str> &p)
{
    int token;
    for (std::list<str>::iterator i = p.begin(); i != p.end(); i++)
    {
        if (string_to_long_positive(*i, token) == false)
        {
            std::cerr << "Error: Tokenisation failed (Non digit detected!)" << std::endl;
            return (1);
        }
        this->lIntToken.push_back(token);
        this->dIntToken.push_back(token);
    }
    if (lIntToken.empty() || dIntToken.empty())
    {
        std::cerr << "Error: Empty input!" << std::endl;
        return (1);
    }
    else if (lIntToken.size() == 1 || dIntToken.size() == 1)
    {
        std::cerr << "Error: Only one element is given" << std::endl;
        return (1);
    }
    return (0);
}

double PmergeMe::getTime()
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1e6 + tv.tv_usec;
}

std::list<int> PmergeMe::algoList(std::list<int>& l)
{
    std::list<int>::iterator it1 = l.begin();
    std::list<int>::iterator it2 = l.begin();
    std::list<int>::iterator ite = l.end();
    ++it2;
    std::list<int> largeList;
    std::list<int> smallList;
    while (it1 != ite || it2 != ite)
    {
        if (*it1 > *it2)
        {
            int tmp = *it1;
            *it1 = *it2;
            *it2 = tmp;
        }
        largeList.push_back(*it2);
        smallList.push_back(*it1);
        ++it1;
        ++it1;
        if (it1 == ite)
        {
            //even numbers
            break;
        }
        ++it2;
        ++it2;
        if (it2 == ite)
        {
            --it2;//odd numbers
            largeList.push_back(*it2);
            break;
        }
    }
    if (largeList.size() > 1)
        largeList = algoList(largeList);
    std::list<int>::iterator itS;
    std::list<int>::iterator itL;
    for (itS = smallList.begin(); itS != smallList.end(); ++itS)
    {
        itL = largeList.begin();
        while (itL != largeList.end() && *itS > *itL)
            itL++;
        largeList.insert(itL, *itS);
    }
    return (largeList);
}

std::deque<int> PmergeMe::algoDeque(std::deque<int>& d)
{
    std::deque<int> largeDeque;
    std::deque<int> smallDeque;
    size_t i = 0;
    while (i < d.size())
    {
        if (i + 1 == d.size())
        {
            largeDeque.push_back(d[i]);//odd numbers
            break;
        }
        if (d[i] > d[i + 1])
        {
            int tmp = d[i];
            d[i] = d[i + 1];
            d[i + 1] = tmp;
        }
        largeDeque.push_back(d[i + 1]);
        smallDeque.push_back(d[i]);
        i += 2;
        if (i == d.size())
            break;//Even numbers
    }
    if (largeDeque.size() > 1)
    largeDeque = algoDeque(largeDeque);
    for (size_t a = 0; a < smallDeque.size(); a++)
    {
        size_t b = 0;
        while (b < largeDeque.size() && smallDeque[a] > largeDeque[b])
            b++;
        largeDeque.insert(largeDeque.begin() + b, smallDeque[a]);
    }
    return (largeDeque);
}

int PmergeMe::hybridSorter(str const& s)
{
    std::list<str> tokens = split(s, ' ');
    if (parseTokens(tokens) == 1)
        return (1);
    double start = getTime();
    this->lIntToken = algoList(this->lIntToken);
    double end = getTime();
    double elapsed = end - start;

    std::list<str>::iterator itt;
    std::list<str>::iterator itte = tokens.end();
    std::cout << "Before: ";
    if (tokens.size() > 10)
    {
        int i = 0;
        for (itt = tokens.begin(); itt != itte; itt++)
        {
            if (i == 10)
                break;
            std::cout << *itt << " ";
            i++;
        }
        std::cout << "...";
    }
    else
    {
        for (itt = tokens.begin(); itt != itte; itt++)
        {
            std::cout << *itt << " ";
        }
    }
    std::cout << std::endl;
    std::list<int>::iterator ite = this->lIntToken.end();
    std::list<int>::iterator it;
    std::cout << "After: ";
    for (it = this->lIntToken.begin(); it != ite; it++)
    {
        std::cout << *it << " ";
    }
    //Time to process a range of 5 elements with std::[..]
    std::cout << std::endl;
    std::cout << "Time to process a range of " << tokens.size()
              << " elements with std::list : ";
    std::cout << std::fixed << std::setprecision(4)
              << elapsed << " us" << std::endl;
    //For deque
    start = getTime();
    dIntToken = algoDeque(dIntToken);
    end = getTime();
    elapsed = end - start;
    
    // std::cout << "After DEQUE: ";
    // size_t i = 0;
    // while (i < dIntToken.size())
    // {
    //     std::cout << dIntToken[i] << " ";
    //     i++;
    // }
    // std::cout << std::endl;
    std::cout << "Time to process a range of " << tokens.size()
              << " elements with std::deque : ";
    std::cout << std::fixed << std::setprecision(4)
              << elapsed << " us" << std::endl;
    return (0);
    
}