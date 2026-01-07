#include "Bureaucrat.hpp"

int main()
{
    std::cout << "=== Test création valide ===" << std::endl;
    try
    {
        Bureaucrat a("Elias", 1);
        Bureaucrat b("Alice", 150);

        std::cout << a << std::endl;
        std::cout << b << std::endl;
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    std::cout << "\n=== Test création invalide ===" << std::endl;
    try
    {
        Bureaucrat c("Bob", 0);
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    try
    {
        Bureaucrat d("Charlie", 151);
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    std::cout << "\n=== Test incrementGrade ===" << std::endl;
    try
    {
        Bureaucrat e("David", 2);
        std::cout << e << std::endl;
        e.incrementGrade();
        std::cout << e << std::endl;
        e.incrementGrade();
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    std::cout << "\n=== Test decrementGrade ===" << std::endl;
    try
    {
        Bureaucrat f("Eva", 149);
        std::cout << f << std::endl;
        f.decrementGrade();
        std::cout << f << std::endl;
        f.decrementGrade(); 
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    return 0;
}
