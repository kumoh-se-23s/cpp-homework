#pragma once
#include "AdStudent.h"

class GiftedStudent : public AdStudent {
public:
    //생성자
    GiftedStudent(const MyString &key, const MyString &name, const MyString &middleSchoolName,
                  const MyString &course, const MyString &tel, const MyString &parentName, const MyString &parentTel);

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
    MyString middleSchoolName;
    MyString parentName;
    MyString parentTel;
};
