#include <iostream>
#include "EmployeeEdu.h"

int EmployeeEdu::lastId = 0;

string EmployeeEdu::generateId()
{
    int tempNum = lastId;
    int tempNumPosition = 0;
    while (tempNum > 9)
    {
        tempNum = tempNum / 10;
        tempNumPosition++;
    }

    string resultId = "E";
    for (int i = 0 ; i < 4 - tempNumPosition ; i++)
    {
        resultId = resultId + "0";
    }
    resultId = resultId + to_string(lastId + 1);
    lastId = lastId + 1;
    return resultId;
}

EmployeeEdu::EmployeeEdu(string id, string name, string course, string phoneNumber, string companyName,
                         string position) : AdStudent(name, course, phoneNumber)
{
    this->id = id;
    this->companyName = companyName;
    this->position = position;

    lastId = lastId > stoi(id.substr(1)) ? lastId : stoi(id.substr(1));
}

EmployeeEdu::EmployeeEdu(string name, string course, string phoneNumber, string companyName,
                         string position) : AdStudent(name, course, phoneNumber)
{
    this->id = this->id = generateId();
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

string EmployeeEdu::writeTo() const {
    return "EmployeeEdu " + id + " " + getName() + " " + companyName + " "
         + position + " " + getCourse() + " " + getPhoneNumber();
}
