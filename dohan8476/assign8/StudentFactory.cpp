#include "StudentFactory.h"
#include "GiftedStudent.h"
#include "LifeLongStudent.h"
#include "EmployEduStudent.h"
#include "ShortTermEduStudent.h"
#include <istream>

AdStudent* StudentFactory::create(const MyString& type) {
    if (type == "Gifted")
        return new GiftedStudent();

    if (type == "LifeLong")
        return new LifeLongStudent();

    if (type == "EmployeeEdu")
        return new EmployEduStudent();

    if (type == "ShortTermEdu")
        return new ShortTermEduStudent();

    return nullptr;
}

AdStudent* StudentFactory::createFromStream(const MyString& type, std::istream& is) {
    if (type == "Gifted") {
        MyString stuId, stuName, midSchool, course, phoneNum, pName, pPhone;
        is >> stuId >> stuName >> midSchool >> course >> phoneNum >> pName >> pPhone;
        return new GiftedStudent(stuId, stuName, midSchool, course, phoneNum, pName, pPhone);
    }
    if (type == "LifeLong") {
        MyString stuId, stuName, course, phoneNum;
        int fee;
        is >> stuId >> stuName >> course >> fee >> phoneNum;
        return new LifeLongStudent(stuId, stuName, course, fee, phoneNum);
    }
    if (type == "EmployeeEdu") {
        MyString stuId, stuName, company, pos, course, phoneNum;
        is >> stuId >> stuName >> company >> pos >> course >> phoneNum;
        return new EmployEduStudent(stuId, stuName, company, pos, course, phoneNum);
    }
    if (type == "ShortTermEdu") {
        MyString stuId, stuName, course, dept, phoneNum;
        is >> stuId >> stuName >> course >> dept >> phoneNum;
        return new ShortTermEduStudent(stuId, stuName, course, dept, phoneNum);
    }
    return nullptr;
}

AdStudent* StudentFactory::createFromConsole(const MyString& type, std::istream& is) {
    createFromStream(type, is);
    //employ랑 short만 id 안받고 나머진 같음
    if (type == "EmployeeEdu") {
        MyString stuName, company, pos, course, phoneNum;
        is >> stuName >> company >> pos >> course >> phoneNum;
        return new EmployEduStudent(stuName, company, pos, course, phoneNum);
    }
    if (type == "ShortTermEdu") {
        MyString stuName, course, dept, phoneNum;
        is >> stuName >> course >> dept >> phoneNum;
        return new ShortTermEduStudent(stuName, course, dept, phoneNum);
    }
    return nullptr;
}
