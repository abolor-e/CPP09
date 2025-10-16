#include "RPN.hpp"

int RPN::inputParse(std::vector<str> &p)
{
    
    size_t i = 1;
    int num;
    if (p.size() > 0)
    {
        std::stringstream ss(p[0]);
        if (ss >> num)
        {
            if (num < 0 || num > 10)
            {
                std::cerr << "Error: Invalid number" << std::endl;
                return (1);
            }
        }
        else
        {
            std::cerr << "Error" << std::endl;
            return (1);
        }
    }
    else
    {
        std::cerr << "Error" << std::endl;
        return (1);
    }
    while (i < p.size())
    {
        bool nbr = false;
        bool operation = false;
        
        std::stringstream s(p[i]);
        if (s >> num)
        {
            if (num < 0 || num > 10)
            {
                std::cerr << "Error: Invalid number" << std::endl;
                return (1);
            }
            nbr = true;
        }
        else
        {
            std::cerr << "Error" << std::endl;
            return (1);
        }

        if (p[i + 1].length() > 1)
        {
            std::cerr << "Error" << std::endl;
            return (1);
        }
        if (p[i + 1][0] != '*' && p[i + 1][0] != '+' && p[i + 1][0] != '-' && p[i + 1][0] == '/')
        {
            std::cerr << "Error: Cannot recognize the operation (possible operations includes +,/,-,*)" << std::endl;
            return (1);
        }
        if (p[i + 1][0] == '*')
        {

        }
        operation = true;
        if (nbr == false || operation == false)
        {
            std::cerr << "Error" << std::endl;
            return (1);
        }
        i += 2;
    }
    return (0);
}
std::vector<str> RPN::split(str const& s, char delimiter)
{
    std::vector<str> tokens;
    std::istringstream ss(s);
    str piece;

    while (getline(ss, piece, delimiter))
    {
        tokens.push_back(piece);
    }
    return tokens;
}

int RPN::mainFunc(const str& s)
{
    std::vector<str> piece = split(s, ' ');
    if (piece.size() < 3)
    {
        std::cerr << "Error" << std::endl;
        return (1);
    }
    if (inputParse(piece) == 1)
        return (1);
    int nbr1, nbr2;
    int n;
    std::stringstream ss(piece[0]);
    ss >> nbr1;
    std::stringstream ss1(piece[1]);
    ss1 >> nbr2;
    if (piece[2][0] == '*')
        nbr1 = nbr1 * nbr2;
    else if (piece[2][0] == '+')
        nbr1 = nbr1 + nbr2;
    else if (piece[2][0] == '-')
        nbr1 = nbr1 - nbr2;
    else if (piece[2][0] == '/')
        nbr1 = nbr1 / nbr2;
    size_t i = 3;
    while (i < piece.size())
    {
        std::stringstream ss(piece[i]);
        ss >> n;
        if (piece[i + 1][0] == '*')
            nbr1 = nbr1 * n;
        else if (piece[i + 1][0] == '+')
            nbr1 = nbr1 + n;
        else if (piece[i + 1][0] == '-')
            nbr1 = nbr1 - n;
        else if (piece[i + 1][0] == '/')
            nbr1 = nbr1 / n;
        i += 2;
    }
    std::cout << nbr1 << std::endl;
    return (0);
}