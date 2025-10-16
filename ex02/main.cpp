#include "PmergeMe.hpp"
#include <iostream>

int main(int ac, char **av)
{
    if (ac != 2)
    {
        std::cerr << "Error: Argument count must be 2!" << std::endl;
        return (1);
    }
    PmergeMe *sorterObj = new PmergeMe();
    if (sorterObj->hybridSorter(av[1]) == 1)
        return (1);
    delete sorterObj;
    return (0);
}