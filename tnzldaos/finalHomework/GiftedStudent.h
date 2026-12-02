//
// Created by 김지환 on 11/24/26.
//

#ifndef CPP_HOMEWORK_GIFTEDSTUDENT_H
#define CPP_HOMEWORK_GIFTEDSTUDENT_H
#include "AdStudent.h"


class GiftedStudent : public AdStudent
{
    string id;
    string middleSchoolName;
    string parentName;
    string parentPhoneNumber;

public:
    GiftedStudent(string id, string name, string course, string phoneNumber,
                  string middleSchoolName, string parentName, string parentPhoneNumber);

    ~GiftedStudent() = default;

    string getId() const override;
    string getMiddleSchoolName();
    string getParentName();
    string getParentPhoneNumber();

    bool operator==(const string& input) const override;
    bool operator>(const AdStudent& adStudent) const override;
    bool operator<(const AdStudent& adStudent) const override;
    void printInfo() const override;
};


#endif //CPP_HOMEWORK_GIFTEDSTUDENT_H
