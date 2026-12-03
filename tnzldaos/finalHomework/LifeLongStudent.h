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
    void setPaidCourseFee(const string& paidCourseFee);

    bool operator==(const string& input) const override;
    bool operator>(const AdStudent& adStudent) const override;
    bool operator<(const AdStudent& adStudent) const override;
    void modify(MyArrayList<string>& parts) override;
    LifeLongStudent* clone() const override;
    void printModifyPrompt() const override;
    void printType() const override;
    void printInfo() const override;
    string writeTo() const override;
};


#endif
