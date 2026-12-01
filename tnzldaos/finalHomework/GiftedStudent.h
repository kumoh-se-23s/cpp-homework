//
// Created by 김지환 on 11/24/26.
//

#ifndef CPP_HOMEWORK_GIFTEDSTUDENT_H
#define CPP_HOMEWORK_GIFTEDSTUDENT_H
#include "AdStudent.h"


class GiftedStudent : public AdStudent
{
    string middleSchoolName;
    string parentName;
    string parentPhoneNumber;

public:
    GiftedStudent(int id, string name, string course, string phoneNumber,
                  string middleSchoolName, string parentName, string parentPhoneNumber);

    ~GiftedStudent() = default;

    string getMiddleSchoolName();
    string getParentName();
    string getParentPhoneNumber();

    void printInfo() const override;
};


#endif //CPP_HOMEWORK_GIFTEDSTUDENT_H
