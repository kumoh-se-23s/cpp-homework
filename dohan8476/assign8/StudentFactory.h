#pragma once
#include "AdStudent.h"
#include "MyString.h"
#include <iosfwd>

//팩토리 패턴 적용 객체 찍어내기 공장
class StudentFactory {
    public:
        static AdStudent* create(const MyString& type);
        static AdStudent* createFromStream(const MyString& type, std::istream& is);
        static AdStudent* createFromConsole(const MyString& type, std::istream& is);
};