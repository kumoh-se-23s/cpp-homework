#include "AdStudent.h"

int AdStudent::getId() const
{
    return id;
}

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

int AdStudent::compareByName(const AdStudent& student) const
{
    if (name < student.name)
    {
        return 1;
    }

    if (name > student.name)
    {
        return -1;
    }

    return 0;
}

bool AdStudent::isSameCourse(const AdStudent& student) const
{
    if (course == student.course)
    {
        return true;
    }

    return false;
}

bool AdStudent::isSameId(const AdStudent& student) const
{
    if (id == student.id)
    {
        return true;
    }

    return false;
}

int AdStudent::compareByPhoneNumber(const AdStudent& student) const
{
    if (phoneNumber < student.phoneNumber)
    {
        return 1;
    }

    if (phoneNumber > student.phoneNumber)
    {
        return -1;
    }

    return 0;
}
