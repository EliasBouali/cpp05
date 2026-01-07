#include "AForm.hpp"
#include "Bureaucrat.hpp"
#include <iostream>

AForm::AForm()
: _name("Default"), _signed(false), _gradeToSign(150), _gradeToExecute(150)
{}

AForm::AForm(const std::string &name, int gradeToSign, int gradeToExecute)
: _name(name), _signed(false),_gradeToSign(gradeToSign), _gradeToExecute(gradeToExecute)
{
  if (_gradeToSign < 1 || _gradeToExecute < 1)
    throw GradeTooHighException();
  if (_gradeToSign > 150 || _gradeToExecute > 150)
    throw GradeTooLowException();
}

AForm::AForm(const AForm &other)
: _name(other._name), _signed(other._signed), _gradeToSign(other._gradeToSign), _gradeToExecute(other._gradeToExecute)
{
}

AForm& AForm::operator=(const AForm &other)
{
  if (this != &other)
  {
    _signed = other._signed;
  }
  return *this;
}

AForm::~AForm(){}

const std::string &AForm::getName() const
{
  return _name;
}

bool AForm::getSigned() const
{
  return _signed;
}

int AForm::getGradeToSign() const
{
  return _gradeToSign;
}

int AForm::getGradeToExecute() const
{
  return _gradeToExecute;
}

void AForm::beSigned(const Bureaucrat &b)
{
  if (b.getGrade() > _gradeToSign)
    throw GradeTooLowException();
  _signed = true;
}

void AForm::execute(Bureaucrat const &executor) const
{
  if (!_signed)
    throw FormNotSignedException();
  if (executor.getGrade() > _gradeToExecute )
    throw GradeTooLowException();
  executeAction();
}

const char *AForm::GradeTooHighException::what() const throw()
{
    return "AForm grade too high";
}

const char *AForm::GradeTooLowException::what() const throw()
{
    return "AForm grade too low";
}

const char *AForm::FormNotSignedException::what() const throw()
{
    return "AForm is not signed";
}

std::ostream &operator<<(std::ostream &out, const AForm &value)
{
    out << "AForm \"" << value.getName() << "\""
        << " [signed: " << (value.getSigned() ? "yes" : "no")
        << ", gradeToSign: " << value.getGradeToSign()
        << ", gradeToExecute: " << value.getGradeToExecute()
        << "]";
    return out;
}
