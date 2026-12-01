//
// Created by 김지환 on 11/24/26.
//

#include <iostream>
#include "GiftedStudent.h"

GiftedStudent::GiftedStudent(int id, string name, string course, string phoneNumber,
                             string middleSchoolName, string parentName, string parentPhoneNumber)
    : AdStudent(id, name, course, phoneNumber)
{
    this->middleSchoolName = middleSchoolName;
    this->parentName = parentName;
    this->parentPhoneNumber = parentPhoneNumber;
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

void GiftedStudent::printInfo() const
{
    cout << "[Gifted] " << getName() << "(" << getId() << ") "
         << middleSchoolName << " " << getCourse() << " " << getPhoneNumber() << " "
         << parentName << "(" << parentPhoneNumber << ")";
}
