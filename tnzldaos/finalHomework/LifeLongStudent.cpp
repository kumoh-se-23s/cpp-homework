//
// Created by 김지환 on 11/24/26.
//

#include <iostream>
#include "LifeLongStudent.h"

LifeLongStudent::LifeLongStudent(string id, string name, string course, string phoneNumber, string paidCourseFee) : AdStudent(name, course, phoneNumber), id(id) {
    this->paidCourseFee = paidCourseFee;
}

string LifeLongStudent::getId() const {
    return id;
}

string LifeLongStudent::getPaidCourseFee() {
    return paidCourseFee;
}

bool LifeLongStudent::operator==(const string& input) const
{
    return id == input || getPhoneNumber() == input;
}

bool LifeLongStudent::operator>(const AdStudent& adStudent) const
{
    if (getName() > adStudent.getName())
    {
        return true;
    }

    if (getName() == adStudent.getName())
    {
        if (getPhoneNumber() > adStudent.getPhoneNumber())
        {
            return true;
        }
        return false;
    }
    return false;
}

bool LifeLongStudent::operator<(const AdStudent& adStudent) const
{
    if (getName() < adStudent.getName())
    {
        return true;
    }

    if (getName() == adStudent.getName())
    {
        if (getPhoneNumber() < adStudent.getPhoneNumber())
        {
            return true;
        }
        return false;
    }

    return false;
}

void LifeLongStudent::printInfo() const
{
    cout << "[LifeLong] " << getName() << "(" << getId() << ") "
         << getCourse() << " " << paidCourseFee << " "
         << getPhoneNumber();
}