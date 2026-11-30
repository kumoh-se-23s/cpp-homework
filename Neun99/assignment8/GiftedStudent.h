#pragma once
#include "AdStudent.h"

class GiftedStudent : public AdStudent {
public:
    GiftedStudent(const MyString &key, const MyString &name, const MyString &middleSchoolName,
                  const MyString &course, const MyString &tel, const MyString &parentName, const MyString &parentTel);

    const MyString &getKey() const override;

    MyString toStringForPrint() const override;
    MyString toStringForSave() const override;
    AdStudent *clone() const override;
    MyString getModifyMessage() const override;
    void modify(istream& in) override;

private:
    MyString key;
    MyString middleSchoolName;
    MyString parentName;
    MyString parentTel;
};
