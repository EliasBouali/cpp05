#include "Form.hpp"
#include "Bureaucrat.hpp"

Form::Form()
: _name("DefaultForm"), _signed(false), _gradeToSign(150), _gradeToExecute(150)
{}

Form::Form(const std::string &name, const int gradeToSign, const int gradeToExecute)
: _name(name), _signed(false), _gradeToSign(gradeToSign), _gradeToExecute(gradeToExecute)
{
  if (_gradeToSign < 1 || _gradeToExecute < 1)
    throw GradeTooHighException();
  if (_gradeToSign > 150 || _gradeToExecute > 150)
    throw GradeTooLowException();
}

Form::Form(const Form &other)
: _name(other._name), _signed(other._signed), _gradeToSign(other._gradeToSign), _gradeToExecute(other._gradeToExecute)
{}

Form& Form::operator=(const Form &other)
{
  if (this != &other)
  {
    _signed = other._signed;
  }
  return *this;
}

Form::~Form() {}

const std::string &Form::getName() const
{
  return _name;
}

bool Form::getSigned() const
{
  return _signed;
}

int Form::getGradeToSign() const
{
  return _gradeToSign;
}

int Form::getGradeToExecute() const
{
  return _gradeToExecute;
}

void Form::beSigned(const Bureaucrat &b)
{
  if (b.getGrade() > _gradeToSign)
    throw GradeTooLowException();
  _signed = true;
}

const char *Form::GradeTooHighException::what() const throw()
{
  return "Form grade is too high";
}

const char *Form::GradeTooLowException::what() const throw()
{
  return "Form grade is too low";
}

std::ostream& operator<<(std::ostream &out, const Form &value)
{
  out << "Form " << value.getName() << " | signed:" << (value.getSigned() ? "yes" : "no")
      << " | grade to sign: " << value.getGradeToSign() << " | grade to execute: " << value.getGradeToExecute();
  return out;
}
