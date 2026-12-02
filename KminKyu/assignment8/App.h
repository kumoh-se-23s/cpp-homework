#pragma once

#include "AdStudent.h"
#include "MyStringFileIO.h"
#include "StudentController.h"

class App {
    StudentController controller;
    MyStringFileIO fileIO;



public:
    App();
    App(int argc, char* argv[]);

    void start();
    int run(const MyString& command);

private:
    //파일에서 학생 정보를 불러오는 메소드
    bool loadFromFile();

    //파일으로 학생 정보를 저장하는 메소드
    void saveToFile();

    void insert();

    void insert(const MyString& studentType, const MyString& input);

    void insert(const MyString& studentType, const MyString& input, const MyString& studentId);

    void search() const;

    void remove();

    void modify();

    //학생 타입에 맞는 학생 객체 리턴 - 콘솔 입력용
    AdStudent *getStudent(const MyString& studentType, const MyString& input);

    //학생 타입에 맞는 학생 객체 리턴 - 파일 입력용
    AdStudent *getStudent(const MyString& studentType, const MyString& input, const MyString& studentId);
};

