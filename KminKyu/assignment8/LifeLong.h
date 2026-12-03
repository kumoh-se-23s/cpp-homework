#pragma once
#include "AdStudent.h"
#include "MyString.h"

class LifeLong : public AdStudent {
    MyString studentId;
    int tutionFee;

    constexpr static int LIFE_LONG_COLUMN = 5;

public:

    LifeLong(const MyArrayList<MyString>& input);

    LifeLong(const MyString &studentId, const MyArrayList<MyString> &input);

    ~LifeLong() override = default;

    const MyString& getStudentId() const override;

    int getTutionFee() const;

    MyString toFileString() const override;

    MyString toString() const override;

    int getInsertFieldCount() override;

    int getUpdateFieldCount() override;

    MyString getUpdateMessage() override;

    void update(const MyArrayList<MyString> &input) override;

    AdStudent *clone() const override;
};

