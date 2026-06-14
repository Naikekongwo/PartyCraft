#include "PartyCraft/PartyCraft.hpp"
#include <cstdlib>
#include <exception>

int main(int argc, char **args)
{
    PartyCraft scripter;

    try
    {
        scripter.StartUp();
    }
    catch (std::exception e)
    {
        std::cout << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}