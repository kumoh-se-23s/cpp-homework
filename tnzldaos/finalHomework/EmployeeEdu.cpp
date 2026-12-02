//
// Created by 김지환 on 11/24/26.
//

#include <iostream>
#include "EmployeeEdu.h"

EmployeeEdu::EmployeeEdu(string id,string name,string course,string phoneNumber, string companyName, string position) : AdStudent(name,course,phoneNumber), id(id){
    this->companyName = companyName;
    this->position = position;
}

string EmployeeEdu::getId() const {
    return id;
}

string EmployeeEdu::getCompanyName() {
    return companyName;
}

string EmployeeEdu::getPosition() {
    return position;
}

bool EmployeeEdu::operator==(const string& input) const
{
    return id == input || getPhoneNumber() == input;
}

bool EmployeeEdu::operator>(const AdStudent& adStudent) const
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

bool EmployeeEdu::operator<(const AdStudent& adStudent) const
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

void EmployeeEdu::printInfo() const
{
    cout << "[EmployeeEdu] " << getName() << "(" << getId() << ") "
         << companyName << " " << position << " "
         << getCourse() << " " << getPhoneNumber();
}
