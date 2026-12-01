//
// Created by 김지환 on 11/24/26.
//

#include <iostream>
#include "LifeLongStudent.h"

LifeLongStudent::LifeLongStudent(int id, string name, string course, string phoneNumber,int paidCourseFee) : AdStudent(id, name, course, phoneNumber) {
    this->paidCourseFee = paidCourseFee;
}

int LifeLongStudent::getPaidCourseFee() {
    return paidCourseFee;
}

void LifeLongStudent::printInfo() const
{
    cout << "[LifeLong] " << getName() << "(" << getId() << ") "
         << getCourse() << " " << paidCourseFee << " "
         << getPhoneNumber();
}