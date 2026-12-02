#include "AdStudent.h"

string AdStudent::getName() const
{
    return name;
}

string AdStudent::getCourse() const
{
    return course;
}

string AdStudent::getPhoneNumber() const
{
    return phoneNumber;
}

void AdStudent::setCourse(const string& course)
{
    this->course = course;
}

void AdStudent::setPhoneNumber(const string& phoneNumber)
{
    this->phoneNumber = phoneNumber;
}
