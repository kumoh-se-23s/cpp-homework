#pragma once
#include "AdStudent.h"

class LifeLongStudent : public AdStudent {
public:
    LifeLongStudent(const MyString &key, const MyString &name, const MyString &course, int bill, const MyString &tel);

    const MyString &getKey() const override;

    MyString toStringForPrint() const override;
    MyString toStringForSave() const override;
    AdStudent *clone() const override;
    MyString getModifyMessage() const override;
    void modify(istream& in) override;

private:
    MyString key;
    int bill;
};
