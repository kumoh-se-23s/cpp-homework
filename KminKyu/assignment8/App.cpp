#include "App.h"
#include <iostream>
#include <fstream>

#include "AdStudent.h"
#include "EmployeeEdu.h"
#include "Gifted.h"
#include "LifeLong.h"
#include "ShortTermEdu.h"

using namespace std;

App::App() : controller(), fileIO(nullptr) {}

App::App(int argc, char* argv[]) : fileIO(argc > 1 ? argv[1] : nullptr) {

    //파일에 적힌 학생 정보 입력
    if (!loadFromFile()) {
        fileIO.closeRead();
    }

    cout << "--------- AdStudent List ---------\n";
    cout << controller;
}

void App::start() {

    int result = 1;
    while (result != 0) {
        cout << "\n[1] View all / [2] Search / [3] Insert New / [4] Modify / [5] Delete / [6] Exit : ";
        MyString command;
        if (!getline(cin, command)) {
            break;
        }
        result = run(command.trim());
        if (result == -1) {
            cout << "<ERROR> Invalid Input\n";
        }
    }
    saveToFile();

}

int App::run(const MyString& command) {
    if (command.length() != 1) {
        return -1;
    }
    switch (command.at(0)) {
        case '1':
            cout << this->controller;
            return 1;
        case '2':
            search();
            return 1;
        case '3':
            insert();
            return 1;
        case '4':
            modify();
            return 1;
        case '5':
            remove();
            return 1;
        case '6':
            return 0;
        default:
            return -1;
    }
}

bool App::loadFromFile() {
    //파일을 열 수 없는 경우
    if (!fileIO.openRead()) {
        controller = StudentController();
        return false;
    }

    ifstream &in = fileIO.getIn();
    MyString skip;


    controller = StudentController();

    MyString studentType, studentId;
    MyString userInput;

    while (!in.eof()) {
        if (in >> studentType >> studentId) {
            getline(in, userInput);
            insert(studentType, userInput.trim(), studentId);
        } else {
            //파일이 종료된 상태가 아니면 버퍼 클리어
            if (!in.eof()) {
                in.clear();
                getline(in, skip);
            }
        }
    }

    fileIO.closeRead();
    return true;
}

void App::saveToFile() {
    MyString command;
    //파일 경로가 존재하지 않는 경우 저장 X
    if (!fileIO.isPath()) {
        return;
    }
    cout << "W/w to save changes to ";
    cout << fileIO.getFilePath();
    cout << " C/c otherwise: ";

    if (!getline(cin, command)) {
        command = "C";
    }
    command.trim();

    if (command.length() == 1 && (command.at(0) == 'W' || command.at(0) == 'w')) {
        cout << "--------- Save changes and Exit ---------";
        if (fileIO.openWrite()) {
            fileIO.getOut() << controller.toFileString();
        }

    } else {
        cout << "--------- Exit without Saving ---------";
    }

    fileIO.closeWrite();
}

//콘솔용 학생 정보 입력
void App::insert() {
    MyString studentType;
    MyString userInput;

    cout << "Input: ";

    if ((cin >> studentType)) {
        getline(cin,userInput);

        insert(studentType, userInput.trim());

    } else {
        if (!cin.eof()) {
            cin.clear();
            getline(cin, userInput);
            cout << "<ERROR> Invalid Input\n";
        }
    }
}

//콘솔용 insert 메소드
void App::insert(const MyString &studentType, const MyString &input) {
    AdStudent* newStudent;
    try {
        newStudent = getStudent(studentType, input);
    } catch (const std::logic_error&) {   //필드 개수가 맞지않아 logic error가 발생한 경우
        cout << "<ERROR> Invalid Input\n";
        return;
    }

    if (newStudent == nullptr) {
        cout << "<ERROR> Invalid Input\n";
    } else if (!controller.insert(newStudent)) {
        cout << "<ERROR> The same ID already exists.\n";
        delete newStudent;
    } else {
        cout << "<INSERT> ";
        cout << *newStudent << "\n";
    }

}

//파일용 insert 메소드
void App::insert(const MyString& studentType, const MyString& input, const MyString& studentId) {
    AdStudent* newStudent;

    //파일을 통한 입력의 경우 별도의 출력 없이 처리

    try {
        newStudent = getStudent(studentType, input, studentId);
    } catch (const std::logic_error&) {
        return;
    }

    if (newStudent != nullptr && !controller.insert(newStudent)) {
        delete newStudent;
    }

}


void App::search() const {
    MyString studentCourse;

    cout << "Input Course : ";

    if (!getline(cin, studentCourse)) {
        return;
    }

    MyArrayList<AdStudent*> result = controller.findByCourse(studentCourse.trim());

    for (int index = 0; index < result.getSize(); ++index) {
        cout << *result.at(index) << "\n";
    }

}

void App::modify() {
    MyString studentId;

    cout << "Input ID or Phone Number(XXX-XXXX-XXXX): ";

    if (!getline(cin, studentId)) {
        return;
    }

    AdStudent* modifyStudent = controller.findByKey(studentId.trim());

    if (modifyStudent == nullptr) {
        cout << "<ERROR> ID or Phone Number is invalid\n";
        return;
    }

    MyString input;

    cout << "Current: " << *modifyStudent << "\n";
    cout << modifyStudent->getUpdateMessage();

    getline(cin, input);

    MyArrayList<MyString> inputs = input.split();

    if (inputs.getSize() != modifyStudent->getUpdateFieldCount()) {
        cout << "<ERROR> Invalid Input\n";
        return;
    }

    //학생 정보를 업데이트 한 결과 반환 (중복 번호인 경우 기존 객체 수정 없이 반환, 수정된 경우 수정된 객체 반환)
    AdStudent* result = controller.update(modifyStudent, inputs);

    if (result == modifyStudent) {
        cout << "<ERROR> The same ID already exists.\n";
    } else {
        cout << "<UPDATE> " << *result << "\n";
    }
}

void App::remove() {
    MyString studentId;

    cout << "Input ID or Phone Number(XXX-XXXX-XXXX): ";
    if (!getline(cin, studentId)) {
        return;
    }

    AdStudent* removeStudent = controller.findByKey(studentId.trim());

    if (removeStudent == nullptr) {
        cout << "<ERROR> ID or Phone Number is invalid\n";
        return;
    }
    cout << *removeStudent << " will be deleted. OK? [Y/N] ";

    MyString answer;
    if (!(getline(cin, answer))) {
        answer = "";
    }
    answer.trim();

    if (answer == "Y" || answer == "y") {
        cout << "<DELETE> " << *removeStudent << "\n";
        
        controller.remove(removeStudent);
    }

}

//콘솔 입력용 학생 객체 생성
AdStudent *App::getStudent(const MyString &studentType, const MyString &input) {
    AdStudent *result;
    MyArrayList<MyString> inputs = input.split();

    if (studentType == "EmployeeEdu") {
        result = new EmployeeEdu(inputs);

    } else if (studentType == "Gifted") {
        result = new Gifted(inputs);

    } else if (studentType == "LifeLong") {
        result = new LifeLong(inputs);

    } else if (studentType == "ShortTermEdu") {
        result = new ShortTermEdu(inputs);

    } else {
        return nullptr;
    }

    return result;

}

//파일 입력용 학생 객체 생성
AdStudent *App::getStudent(const MyString& studentType, const MyString& input, const MyString& studentId) {
    AdStudent *result;
    MyArrayList<MyString> inputs = input.split();
    if (studentType == "EmployeeEdu") {
        result = new EmployeeEdu(studentId, inputs);

    } else if (studentType == "Gifted") {
        result = new Gifted(studentId, inputs);

    } else if (studentType == "LifeLong") {
        result = new LifeLong(studentId, inputs);

    } else if (studentType == "ShortTermEdu") {
        result = new ShortTermEdu(studentId, inputs);

    } else {
        return nullptr;
    }

    return result;
}
