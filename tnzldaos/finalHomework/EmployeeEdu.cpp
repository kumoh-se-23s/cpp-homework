#include <iostream>
#include "EmployeeEdu.h"

int EmployeeEdu::lastId = 0;

EmployeeEdu::EmployeeEdu(string id, string name, string course, string phoneNumber, string companyName,
                         string position) : AdStudent(name, course, phoneNumber)
{
    this->id = id;
    this->companyName = companyName;
    this->position = position;

    lastId = lastId > stoi(id) ? stoi(id) : lastId;
}

EmployeeEdu::EmployeeEdu(string name, string course, string phoneNumber, string companyName,
                         string position) : AdStudent(name, course, phoneNumber)
{
    this->id = to_string(lastId + 1);
    this->companyName = companyName;
    this->position = position;
}

string EmployeeEdu::getId() const
{
    return id;
}

string EmployeeEdu::getCompanyName()
{
    return companyName;
}

string EmployeeEdu::getPosition()
{
    return position;
}

void EmployeeEdu::setCompanyName(const string& companyName)
{
    this->companyName = companyName;
}

void EmployeeEdu::setPosition(const string& position)
{
    this->position = position;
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

void EmployeeEdu::modify(MyArrayList<string>& parts)
{
    setCompanyName(parts.get(0));
    setPosition(parts.get(1));
    setCourse(parts.get(2));
    setPhoneNumber(parts.get(3));
}

EmployeeEdu* EmployeeEdu::clone() const
{
    return new EmployeeEdu(*this);
}

void EmployeeEdu::printModifyPrompt() const
{
    cout << "Input Modified Info with Company Position Course Tel\n";
}

void EmployeeEdu::printType() const
{
    cout << "[EmployeeEdu]";
}

void EmployeeEdu::printInfo() const
{
    cout << "[EmployeeEdu] " << getName() << "(" << getId() << ") "
        << companyName << " " << position << " "
        << getCourse() << " " << getPhoneNumber();
}
