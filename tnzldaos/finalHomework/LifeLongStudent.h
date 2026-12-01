//
// Created by 김지환 on 11/24/26.
//

#ifndef CPP_HOMEWORK_LIFELONGSTUDENT_H
#define CPP_HOMEWORK_LIFELONGSTUDENT_H
#include <string>

#include "GiftedStudent.h"
using namespace std;

class LifeLongStudent : public AdStudent {
    int paidCourseFee;

public:
    LifeLongStudent(int id, string name, string course, string phoneNumber,int paidCourseFee);

    ~LifeLongStudent() = default;

    int getPaidCourseFee();

    void printInfo() const override;
};


#endif //CPP_HOMEWORK_LIFELONGSTUDENT_H
