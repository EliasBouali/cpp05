#include <iostream>
#include <cstdlib>
#include <ctime>

#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

static void title(const std::string &t)
{
    std::cout << "\n========== " << t << " ==========\n";
}

int main()
{
    // Seed du hasard (UNE seule fois)
    std::srand(std::time(NULL));

    Bureaucrat boss("Boss", 1);
    Bureaucrat exec5("Exec5", 5);
    Bureaucrat mid50("Mid50", 50);
    Bureaucrat low150("Low150", 150);

    // -------------------- SHRUBBERY --------------------
    title("Shrubbery: execute without signing (should fail)");
    try
    {
        ShrubberyCreationForm f("home");
        std::cout << f << std::endl;
        boss.executeForm(f); // pas signé -> fail
    }
    catch (std::exception &e)
    {
        std::cout << "Unexpected exception in main: " << e.what() << std::endl;
    }

    title("Shrubbery: sign OK (boss), execute FAIL (low150 too low for exec)");
    try
    {
        ShrubberyCreationForm f("garden");
        std::cout << f << std::endl;

        f.beSigned(boss);          // OK
        low150.executeForm(f);     // exec 137, low150=150 -> fail
    }
    catch (std::exception &e)
    {
        std::cout << "Unexpected exception in main: " << e.what() << std::endl;
    }

    title("Shrubbery: sign OK (boss), execute OK (boss)");
    try
    {
        ShrubberyCreationForm f("park");
        std::cout << f << std::endl;

        f.beSigned(boss);
        boss.executeForm(f);       // OK -> crée le fichier park_shrubbery
    }
    catch (std::exception &e)
    {
        std::cout << "Unexpected exception in main: " << e.what() << std::endl;
    }

    // -------------------- ROBOTOMY --------------------
    title("Robotomy: sign FAIL (mid50 too low to sign 72?) (should fail)");
    try
    {
        RobotomyRequestForm f("Bender");
        std::cout << f << std::endl;

        f.beSigned(low150); // doit fail
        boss.executeForm(f);
    }
    catch (std::exception &e)
    {
        std::cout << "Caught in main (expected): " << e.what() << std::endl;
    }

    title("Robotomy: sign OK (boss), execute OK (boss) 50/50");
    try
    {
        RobotomyRequestForm f("Wall-E");
        std::cout << f << std::endl;

        f.beSigned(boss);
        boss.executeForm(f); // 50/50
    }
    catch (std::exception &e)
    {
        std::cout << "Unexpected exception in main: " << e.what() << std::endl;
    }

    // -------------------- PRESIDENTIAL --------------------
    title("Presidential: sign FAIL (mid50 too low, needs 25) (should fail)");
    try
    {
        PresidentialPardonForm f("Arthur Dent");
        std::cout << f << std::endl;

        f.beSigned(mid50); // 50 > 25 -> fail
        boss.executeForm(f);
    }
    catch (std::exception &e)
    {
        std::cout << "Caught in main (expected): " << e.what() << std::endl;
    }

    title("Presidential: sign OK (boss), execute FAIL (mid50 too low for exec 5)");
    try
    {
        PresidentialPardonForm f("Ford Prefect");
        std::cout << f << std::endl;

        f.beSigned(boss);
        mid50.executeForm(f); // 50 > 5 -> fail
    }
    catch (std::exception &e)
    {
        std::cout << "Unexpected exception in main: " << e.what() << std::endl;
    }

    title("Presidential: sign OK (boss), execute OK (exec5=5)");
    try
    {
        PresidentialPardonForm f("Trillian");
        std::cout << f << std::endl;

        f.beSigned(boss);
        exec5.executeForm(f); // OK
    }
    catch (std::exception &e)
    {
        std::cout << "Unexpected exception in main: " << e.what() << std::endl;
    }

    return 0;
}
