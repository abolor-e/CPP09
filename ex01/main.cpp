#include "RPN.hpp"

int main(int ac, char **av)
{
    if (ac != 2)
    {
        std::cerr << "Error: Argument count must be two (Executable + input)" << std::endl;
        return (1);
    }
    RPN *a = new RPN();
    if (a->mainFunc(av[1]) == 1)
        return (1);

    delete a;
    return (0);
}