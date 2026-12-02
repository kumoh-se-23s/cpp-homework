//
// Created by 김지환 on 11/24/26.
//

#include <iostream>
#include "GiftedStudent.h"

GiftedStudent::GiftedStudent(string id, string name, string course, string phoneNumber,
                             string middleSchoolName, string parentName, string parentPhoneNumber)
    : AdStudent(name, course, phoneNumber), id(id)
{
    this->middleSchoolName = middleSchoolName;
    this->parentName = parentName;
    this->parentPhoneNumber = parentPhoneNumber;
}

string GiftedStudent::getId() const {
    return id;
}


string GiftedStudent::getMiddleSchoolName() {
    return middleSchoolName;
}

string GiftedStudent::getParentName() {
    return parentName;
}

string GiftedStudent::getParentPhoneNumber() {
    return parentPhoneNumber;
}

bool GiftedStudent::operator==(const string& input) const
{
    return id == input || getPhoneNumber() == input;
}

bool GiftedStudent::operator>(const AdStudent& adStudent) const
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

bool GiftedStudent::operator<(const AdStudent& adStudent) const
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

void GiftedStudent::printInfo() const
{
    cout << "[Gifted] " << getName() << "(" << getId() << ") "
         << middleSchoolName << " " << getCourse() << " " << getPhoneNumber() << " "
         << parentName << "(" << parentPhoneNumber << ")";
}
