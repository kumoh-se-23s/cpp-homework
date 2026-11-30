#include "App.h"
#include <iostream>
#include <fstream>

#include "AdStudent.h"

using namespace std;

App::App() : controller(), fileIO(nullptr) {}

App::App(int argc, char* argv[]) : fileIO(argc > 1 ? argv[1] : nullptr) {
    if (!loadFromFile()) {
        fileIO.closeRead();
    }
    cout << "*********************************************\n"
            "--------- AdStudent List ---------\n";
    cout << controller;
}

void App::start() {
    char command = '\0';
    MyString clear;
    while (command != '6') {
        if (!(cin >> command)) {
            cin.clear();
            getline(cin, clear);
        } else {
            run(command);
        }
    }
    saveToFile();
}

void App::run(char command) {
    switch (command) {
        case '1':
            cout << this->controller;
            break;
        case '2':
            search();
            break;
        case '3':
            insert();
            break;
        case '4':
            modify();
            break;
        case '5':
            remove();
            break;
        case '6':
            return;
        default:
            cout << "<ERROR> Invalid Input\n";
    }
}

bool App::loadFromFile() {
    if (!fileIO.openRead()) {
        controller = StudentController();
        return false;
    }

    ifstream &in = fileIO.getIn();
    MyString skip;


    controller = StudentController();

    MyString studentType;
    MyString userInput;

    while (!in.eof()) {
        if (in >> studentType) {
            getline(in, userInput);
            insert(studentType, userInput, true);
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

bool App::saveToFile() {
    char command = '\0';
    MyString clear;
    while (command != 'W' && command != 'C' && command != 'w' && command != 'c') {
        if (!(cin >> command)) {
            cin.clear();
            getline(cin, clear);
        } else {
            if (command != 'W' && command != 'C' && command != 'w' && command != 'c') {
                cout << "<ERROR> Invalid Input\n";
            }
        }
    }
    if (!fileIO.openWrite()) {
        return false;
    }

    fileIO.getOut() << controller;
    fileIO.closeWrite();
    return true;
}


void App::insert() {
    MyString studentType;
    MyString userInput;

    cout << "Input: ";

    if ((cin >> studentType)) {
        getline(cin,userInput);
        insert(studentType, userInput, false);
    } else {
        if (!cin.eof()) {
            cin.clear();
            getline(cin, userInput);
            cout << "<ERROR> Invalid Input\n";
        }
    }
}

void App::insert(const MyString& studentType, const MyString& input, bool isFile) {
    AdStudent* newStudent = getStudent(studentType, input, isFile);
    if (newStudent == nullptr) {
        cout << "<ERROR> Invalid Input\n";
    } else if (!controller.insert(newStudent)) {

    } else {
        cout
    }

}

void App::search() {
    MyString studentCourse;
    MyString clear;
    cout << "Input Course : ";
    if (!(cin >> studentCourse)) {
        if (!cin.eof()) {
            cin.clear();
            getline(cin, clear);
        }
        return;
    }

    getline(cin, clear);
    cout << controller.findByCourse(studentCourse);

}

void App::modify() {
}

void App::remove() {
    MyString studentId;
    MyString clear;
    if (!(cin >> studentId)) {
        if (!cin.eof()) {
            cin.clear();
            getline(cin, clear);
        }
        return;
    }

    getline(cin, clear);
    AdStudent removeStudent = controller.findByStudent(studentId);
    cout << removeStudent << "will be deleted. OK? [Y/N]";
}

AdStudent *App::getStudent(const MyString &type) {
    if (type == "")
}
