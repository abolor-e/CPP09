#include "BitcoinExchange.hpp"

int main(int ac, char **av)
{
    if (ac != 2)
    {
        std::cout << "Executable + file name! (Only 2 arguments please)" << std::endl;
        return (1);
    }
    BitcoinExchange *a = new BitcoinExchange();
    int i = a->headFunc(av[1]);
    if (i == 1)
    {
        return (1);
    }
    delete a;
    return (0);
}