#include "Intern.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <iostream>


static AForm *createShrubbery(const std::string &target)
{
  return new ShrubberyCreationForm(target);
}

static AForm *createRobotomy(const std::string &target)
{
  return new RobotomyRequestForm(target);
}

static AForm *createPresidential(const std::string &target)
{
  return new PresidentialPardonForm(target);
}

Intern::Intern(){}

Intern::Intern(const Intern &other)
{
  (void)other;
}

Intern& Intern::operator=(const Intern &other)
{
  (void)other;
  return *this;
}

Intern::~Intern(){}


AForm *Intern::makeForm(const std::string &formName, const std::string &target) const
{
  const std::string name[3] =
  {
    "shrubbery creation",
    "robotomy request",
    "presidential pardon"
  };

  AForm *(*creators[3])(const std::string &) =
  {
    &createShrubbery,
    &createRobotomy,
    &createPresidential
  };

  for (int i = 0; i < 3; i++)
  {
    if (formName == name[i])
    {
      AForm *form = creators[i](target);
      std::cout << "Intern creates " << form->getName() << std::endl;
      return form;
    }
  }
  std::cout << "Intern cannot create form: \"" << formName << "\" (unknown form)" << std::endl;
  return 0;
}
