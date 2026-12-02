//
// Created by 김지환 on 11/24/26.
//

#include <iostream>
#include "ShortTermEdu.h"

ShortTermEdu::ShortTermEdu(string id, string name, string course, string phoneNumber, string programDepartment) : AdStudent(name, course, phoneNumber), id(id) {
    this->programDepartment = programDepartment;
}

string ShortTermEdu::getId() const {
    return id;
}

string ShortTermEdu::getProgramDepartment() {
    return programDepartment;
}

bool ShortTermEdu::operator==(const string& input) const
{
    return id == input || getPhoneNumber() == input;
}

bool ShortTermEdu::operator>(const AdStudent& adStudent) const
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

bool ShortTermEdu::operator<(const AdStudent& adStudent) const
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

void ShortTermEdu::printInfo() const
{
    cout << "[ShortTermEdu] " << getName() << "(" << getId() << ") "
         << getCourse() << " " << programDepartment << " "
         << getPhoneNumber();
}
