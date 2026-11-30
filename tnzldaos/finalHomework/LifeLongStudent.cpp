//
// Created by 김지환 on 11/24/26.
//

#include "LifeLongStudent.h"

LifeLongStudent::LifeLongStudent(int id, string name, string course, string phoneNumber,int paidCourseFee) : AdStudent(id, name, course, phoneNumber) {
    this->paidCourseFee = paidCourseFee;
}

int LifeLongStudent::getPaidCourseFee() {
    return paidCourseFee;
}