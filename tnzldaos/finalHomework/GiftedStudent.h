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

    void setMiddleSchoolName(const string& middleSchoolName);
    void setParentName(const string& parentName);
    void setParentPhoneNumber(const string& parentPhoneNumber);

    void modify(MyArrayList<string>& parts) override;
    GiftedStudent* clone() const override;
    void printModifyPrompt() const override;
    void printType() const override;
    void printInfo() const override;
    string writeTo() const override;
};


#endif
