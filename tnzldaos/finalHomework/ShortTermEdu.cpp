#include <iostream>
#include "ShortTermEdu.h"

#include "EmployeeEdu.h"

int ShortTermEdu::lastId = 0;

ShortTermEdu::ShortTermEdu(string id, string name, string course, string phoneNumber, string programDepartment) : AdStudent(name, course, phoneNumber) {
    this->id = id;
    this->programDepartment = programDepartment;

    lastId = lastId > stoi(id) ? stoi(id) : lastId;
}

ShortTermEdu::ShortTermEdu(string name, string course, string phoneNumber,string programDepartment): AdStudent(name, course, phoneNumber)
{
    this->id = this->id = to_string(lastId + 1);;
    this->programDepartment = programDepartment;
}

string ShortTermEdu::getId() const {
    return id;
}

string ShortTermEdu::getProgramDepartment() {
    return programDepartment;
}

void ShortTermEdu::setProgramDepartment(const string& programDepartment) {
    this->programDepartment = programDepartment;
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

void ShortTermEdu::modify(MyArrayList<string>& parts)
{
    setCourse(parts.get(0));
    setProgramDepartment(parts.get(1));
    setPhoneNumber(parts.get(2));
}

ShortTermEdu* ShortTermEdu::clone() const
{
    return new ShortTermEdu(*this);
}

void ShortTermEdu::printModifyPrompt() const
{
    cout << "Input Modified Info with Course Dept Tel\n";
}

void ShortTermEdu::printType() const
{
    cout << "[ShortTermEdu]";
}

void ShortTermEdu::printInfo() const
{
    cout << "[ShortTermEdu] " << getName() << "(" << getId() << ") "
         << getCourse() << " " << programDepartment << " "
         << getPhoneNumber();
}
