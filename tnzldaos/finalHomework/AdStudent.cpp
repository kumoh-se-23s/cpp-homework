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

bool AdStudent::operator==(const string& input) const
{
    if (course == input)
    {
        return true;
    }

    return false;
}