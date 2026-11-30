#pragma once
#include "AdStudent.h"
#include "MyString.h"

class LifeLong : public AdStudent {
    MyString studentId;
    int tutionFee;

    constexpr static int LIFE_LONG_COLUMN = 5;

public:

    LifeLong(const MyArrayList<MyString>& input);

    ~LifeLong() override = default;

    const MyString& getStudentId() const override;

    int getTutionFee() const;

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

