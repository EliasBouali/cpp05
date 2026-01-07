#include "Bureaucrat.hpp"
#include "Form.hpp"
#include <iostream>

int main(void)
{
    std::cout << "=== Construction tests ===" << std::endl;
    try
    {
        Form a("A", 50, 20);
        std::cout << a << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << "Unexpected error: " << e.what() << std::endl;
    }

    try
    {
        Form badHigh("BAD_HIGH", 0, 10);
        std::cout << badHigh << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << "Expected error (too high): " << e.what() << std::endl;
    }

    try
    {
        Form badLow("BAD_LOW", 151, 10);
        std::cout << badLow << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << "Expected error (too low): " << e.what() << std::endl;
    }

    std::cout << "\n=== Signing tests (via Bureaucrat::signForm) ===" << std::endl;
    Bureaucrat boss("Boss", 1);
    Bureaucrat intern("Intern", 150);
    Form contract("Contract", 42, 10);

    std::cout << boss << std::endl;
    std::cout << intern << std::endl;
    std::cout << contract << std::endl;

    intern.signForm(contract);  // should fail
    boss.signForm(contract);    // should succeed

    std::cout << contract << std::endl;

    std::cout << "\n=== Copy / assignment tests ===" << std::endl;
    Form copy(contract);
    std::cout << "Original: " << contract << std::endl;
    std::cout << "Copy:     " << copy << std::endl;

    Form assign("Assign", 100, 100);
    assign = contract;
    std::cout << "Assign:   " << assign << std::endl;

    return 0;
}

