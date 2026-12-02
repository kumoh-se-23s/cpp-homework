//
// Created by 김지환 on 11/24/26.
//

#ifndef CPP_HOMEWORK_LIFELONGSTUDENT_H
#define CPP_HOMEWORK_LIFELONGSTUDENT_H
#include <string>

#include "GiftedStudent.h"
using namespace std;

class LifeLongStudent : public AdStudent {
    string id;
    string paidCourseFee;

public:
    LifeLongStudent(string id, string name, string course, string phoneNumber, string paidCourseFee);

    ~LifeLongStudent() = default;

    string getId() const override;
    string getPaidCourseFee();

    bool operator==(const string& input) const override;
    bool operator>(const AdStudent& adStudent) const override;
    bool operator<(const AdStudent& adStudent) const override;
    void printInfo() const override;
};


#endif //CPP_HOMEWORK_LIFELONGSTUDENT_H
