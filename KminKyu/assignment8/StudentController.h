#pragma once

#include "MyString.h"
#include "AdStudent.h"
#include "SinglyLinkedList.h"

class StudentController {
    SinglyLinkedList<AdStudent> studentList;
public:
    StudentController();

    ~StudentController() = default;

    StudentController(const StudentController &) = delete;

    StudentController(StudentController &&other) noexcept;

    StudentController &operator=(const StudentController &) = delete;

    StudentController &operator=(StudentController &&other) noexcept;

    //학생 삽입을 위한 메소드 -> 중복 존재하는 학생일 시 false 반환
    bool insert(AdStudent *adStudent);

    //course search를 위한 메소드
    const MyArrayList<AdStudent *> findByCourse(const MyString& course) const;

    //modify용 조회 메소드, 존재하지 않으면 nullptr을 리턴하여 처리
    AdStudent* findByKey(const MyString& studentKey) const;

    //학생의 값을 input으로 수정하는 메소드 -> 입력이 잘못됐을시 false 반환
    bool update(AdStudent *adStudent, const MyString& input);

    //학생 객체를 삭제하는 연산을 수행하는 메소드
    void remove(AdStudent *adStudent);

    //파일 출력용 메소드
    MyString toFileString() const;

    //콘솔 출력용 메소드
    void print(std::ostream& out) const;
};

//콘솔 출력용 메소드
std::ostream& operator<<(std::ostream& out, const StudentController& studentController);


