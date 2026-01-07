#include "Intern.hpp"
#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(std::time(NULL));

    Intern intern;
    Bureaucrat boss("Boss", 1);
    Bureaucrat mid50("Mid50", 50);
    Bureaucrat low150("Low150", 150);

    std::cout << "========== Bureaucrats ==========" << std::endl;
    std::cout << boss << std::endl;
    std::cout << mid50 << std::endl;
    std::cout << low150 << std::endl;

    std::cout << "\n========== Intern creates valid forms ==========" << std::endl;
    AForm *shrub = intern.makeForm("shrubbery creation", "home");
    AForm *robo  = intern.makeForm("robotomy request", "Wall-E");
    AForm *pres  = intern.makeForm("presidential pardon", "Trillian");

    std::cout << "\n========== Shrubbery: execute without signing (should fail) ==========" << std::endl;
    if (shrub)
        boss.executeForm(*shrub);

    std::cout << "\n========== Shrubbery: sign OK (boss), execute FAIL (low150 too low for exec) ==========" << std::endl;
    if (shrub)
    {
        boss.signForm(*shrub);
        low150.executeForm(*shrub);
    }

    std::cout << "\n========== Shrubbery: execute OK (boss) ==========" << std::endl;
    if (shrub)
        boss.executeForm(*shrub);

    std::cout << "\n========== Robotomy: sign OK (boss), execute OK (boss) 50/50 ==========" << std::endl;
    if (robo)
    {
        boss.signForm(*robo);
        boss.executeForm(*robo);
    }

    std::cout << "\n========== Presidential: sign OK (boss), execute FAIL (mid50 too low for exec 5) ==========" << std::endl;
    if (pres)
    {
        boss.signForm(*pres);
        mid50.executeForm(*pres);
    }

    std::cout << "\n========== Presidential: execute OK (boss) ==========" << std::endl;
    if (pres)
        boss.executeForm(*pres);

    std::cout << "\n========== Intern unknown form ==========" << std::endl;
    AForm *bad = intern.makeForm("totally unknown form", "target");
    if (!bad)
        std::cout << "Returned NULL as expected." << std::endl;

    delete shrub;
    delete robo;
    delete pres;
    delete bad;

    return 0;
}

