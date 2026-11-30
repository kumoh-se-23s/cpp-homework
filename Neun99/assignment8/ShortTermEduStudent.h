#pragma once
#include "AdStudent.h"

class ShortTermEduStudent : public AdStudent {
public:
    static int keyValue;
    ShortTermEduStudent(const MyString& key, const MyString& name, const MyString& course, const MyString& department, const MyString& tel);

    const MyString &getKey() const override;

    MyString toStringForPrint() const override;
    MyString toStringForSave() const override;
    AdStudent *clone() const override;
    MyString getModifyMessage() const override;
    void modify(istream& in) override;
private:
    MyString key;
    MyString department;
};