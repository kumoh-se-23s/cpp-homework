#pragma once
#include "AdStudent.h"

class Gifted : public AdStudent {
    MyString studentId;
    MyString middleSchoolName;
    MyString parentName;
    MyString parentTel;

    constexpr static int GIFTED_COLUMN = 7;


public:

    Gifted(const MyArrayList<MyString>& input);

    ~Gifted() override = default;

    const MyString& getStudentId() const override;

    const MyString& getMiddleSchoolName() const;

    const MyString& getParentName() const;

    const MyString& getParentTel() const;

    bool operator==(const AdStudent &other) const override;

    bool operator!=(const AdStudent &other) const override;

    bool operator==(const MyString &studentKey) const override;

    bool operator!=(const MyString &studentKey) const override;

    MyString toFileString() const override;

    MyString toString() const override;

    int getInsertFieldCount() override;

    int getUpdateFieldCount() override;

    MyString getUpdateMessage() override;

    void update(const MyArrayList<MyString> &input) override;
};




