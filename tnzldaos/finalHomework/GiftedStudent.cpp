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

void GiftedStudent::setMiddleSchoolName(const string& middleSchoolName) {
    this->middleSchoolName = middleSchoolName;
}

void GiftedStudent::setParentName(const string& parentName) {
    this->parentName = parentName;
}

void GiftedStudent::setParentPhoneNumber(const string& parentPhoneNumber) {
    this->parentPhoneNumber = parentPhoneNumber;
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

void GiftedStudent::modify(MyArrayList<string>& parts)
{
    setMiddleSchoolName(parts.get(0));
    setCourse(parts.get(1));
    setPhoneNumber(parts.get(2));
    setParentName(parts.get(3));
    setParentPhoneNumber(parts.get(4));
}

GiftedStudent* GiftedStudent::clone() const
{
    return new GiftedStudent(*this);
}

void GiftedStudent::printModifyPrompt() const
{
    cout << "Input Modified Info with School Course Tel ParentName ParentTel\n";
}

void GiftedStudent::printType() const
{
    cout << "[Gifted]";
}

void GiftedStudent::printInfo() const
{
    cout << "[Gifted] " << getName() << "(" << getId() << ") "
         << middleSchoolName << " " << getCourse() << " " << getPhoneNumber() << " "
         << parentName << "(" << parentPhoneNumber << ")";
}

string GiftedStudent::writeTo() const {
    return "Gifted " + id + " " + getName() + " " + middleSchoolName + " "
         + getCourse() + " " + getPhoneNumber() + " "
         + parentName + " " + parentPhoneNumber;
}
