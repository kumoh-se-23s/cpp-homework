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

void LifeLongStudent::setPaidCourseFee(const string& paidCourseFee) {
    this->paidCourseFee = paidCourseFee;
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

void LifeLongStudent::modify(MyArrayList<string>& parts)
{
    setCourse(parts.get(0));
    setPaidCourseFee(parts.get(1));
    setPhoneNumber(parts.get(2));
}

LifeLongStudent* LifeLongStudent::clone() const
{
    return new LifeLongStudent(*this);
}

void LifeLongStudent::printModifyPrompt() const
{
    cout << "Input Modified Info with Course Amount Tel\n";
}

void LifeLongStudent::printType() const
{
    cout << "[LifeLong]";
}

void LifeLongStudent::printInfo() const
{
    cout << "[LifeLong] " << getName() << "(" << getId() << ") "
         << getCourse() << " " << paidCourseFee << " "
         << getPhoneNumber();
}
string LifeLongStudent::writeTo() const {
    return "LifeLong " + id + " " + getName() + " " + getCourse() + " "
         + paidCourseFee + " " + getPhoneNumber();
}
