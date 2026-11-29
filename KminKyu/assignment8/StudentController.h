#pragma once
#include "AdStudent.h"
#include "SinglyLinkedList.h"

class StudentController {
    SinglyLinkedList<AdStudent> studentList;
public:
    bool insert(const AdStudent *adstudent);

    //course search를 위한 메소드
    const MyArrayList<AdStudent *> findByCourse(const MyString& course);

    //modify용 조회 메소드, 존재하지 않으면 nullptr을 리턴하여 처리
    AdStudent* findByKey(const MyString& studentKey);

    //학생의 값을 input으로 수정하는 메소드
    bool update(AdStudent* updateStudent, const MyString& input);

    //key로 조회 후 삭제 -> key가 존재하지 않으면 false 리턴
    bool remove(const MyString& studentKey);

    //파일 출력용 메소드
    MyString toFileString();
};

//콘솔 출력용 메소드
std::ostream& operator<<(std::ostream& out, const StudentController& studentController);


