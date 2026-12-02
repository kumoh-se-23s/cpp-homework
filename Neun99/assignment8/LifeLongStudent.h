#pragma once
#include "AdStudent.h"

class LifeLongStudent : public AdStudent {
public:
    //생성자
    LifeLongStudent(const MyString &key, const MyString &name, const MyString &course, int bill, const MyString &tel);

    //getter
    const MyString &getKey() const override;

    //기능
    MyString toStringForPrint() const override;
    MyString toStringForSave() const override;
    AdStudent *clone() const override;
    MyString getModifyMessage() const override;
    void modify(istream& in) override;

private:
    MyString key;
    int bill;
};