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

bool AdStudent::operator==(const string& input) const
{
    return getId() == input || phoneNumber == input;
}

bool AdStudent::operator<(const AdStudent& adStudent) const
{
    if (name != adStudent.name)
    {
        return name < adStudent.name;
    }

    return phoneNumber < adStudent.phoneNumber;
}

bool AdStudent::operator>(const AdStudent& adStudent) const
{
    return adStudent < *this;
}
