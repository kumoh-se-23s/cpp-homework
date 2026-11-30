#include "StudentManageApp.h"
#include "GiftedStudent.h"
#include "LifeLongStudent.h"
#include "EmployeeEduStudent.h"
#include "ShortTermEduStudent.h"
#include "MyIterator.hpp"

void StudentManageApp::run(const char* file) {
    isRunning = true;
    readfile(file);
    cout << "--------- AdStudent List ---------" << endl;
    viewAll();
    while (isRunning) {
        int input;
        printMenu();

        cin >> input;
        handleInput(input, file);
    }
}

//private-------------------------------------
//파일io---------------------------
void StudentManageApp::readfile(const char* file) {
    ifstream instream;
    instream.open(file);

    for (AdStudent* newStudent = createStudentWithFile(instream); newStudent != nullptr; newStudent = createStudentWithFile(instream)) {
        list.addAsc(newStudent);

        if (newStudent->getKey().at(0) == 'S') { //S 키값 갱신
            int num = stoi(newStudent->getKey(), 1);
            if (ShortTermEduStudent::keyValue < num)
                ShortTermEduStudent::keyValue = num;

        } else if (newStudent->getKey().at(0) == 'E') { //E 키값 갱신
            int num = stoi(newStudent->getKey(), 1);
            if (EmployeeEduStudent::keyValue < num)
                EmployeeEduStudent::keyValue = num;
        }
    }

    instream.close();
}

void StudentManageApp::savefile(const char *file) {
    ofstream outstream;
    outstream.open(file);

    MyIterator<AdStudent> iterator = list.getIterator();
    while (iterator.hasNext()) {
        outstream << iterator.next().toStringForSave() << endl;
    }

    outstream.close();
}

//기능--------------------------------------
void StudentManageApp::printMenu() {
    cout << "\n[1] View all / [2] Search / [3] Insert New / [4] Modify / [5] Delete / [6] Exit : ";
}

void StudentManageApp::handleInput(int input, const char* file) {
    switch (input) {
        case 1:
            viewAll();
            break;
        case 2:
            search();
            break;
        case 3:
            insert();
            break;
        case 4:
            modify();
            break;
        case 5:
            remove();
            break;
        case 6:
            exit(file);
            break;
        default:
            cout << "<ERROR> Invalid Input." << endl;
            break;
    }
}

void StudentManageApp::viewAll() const {
    for (MyIterator<AdStudent> iterator = list.getIterator(); iterator.hasNext();) {
        cout << iterator.next().toStringForPrint() << endl;
    }
}

void StudentManageApp::search() {
    cout << "Input Course : ";
    MyString targetCourse;
    cin >> targetCourse;

    for (MyIterator<AdStudent> iterator = list.getIterator(); iterator.hasNext();) {
        if (iterator.next().getCourse() == targetCourse)
            cout << iterator.get().toStringForPrint() << endl;
    }
}

void StudentManageApp::insert() {
    cout << "Input: ";
    AdStudent* newStudent = createStudentWithInput();

    if (newStudent == nullptr) { //잘못된 입력 -> 에러
        cout << "<ERROR> Invalid Input." << endl;
    } else { //학생 만들어졌으면 중복검사 해보고 삽입
        if (list.findByKey(newStudent->getKey()) == nullptr) { //중복키 없으면 삽입 //TODO
            list.addAsc(newStudent);
            cout << "<INSERT> " << newStudent->toStringForPrint() << endl;
        } else { //중복키 -> 에러, 만든 학생 delete
            cout << "<ERROR> The same ID already exists." << endl;
            delete newStudent;
        }
    }
}

void StudentManageApp::modify() {
    cout << "Input ID or Phone Number(XXX-XXXX-XXXX): ";
    MyString key;
    cin >> key;
    AdStudent* target = list.findByKey(key);

    if (target == nullptr) { //존재하지 않는 키값
        cout << "<ERROR> ID or Phone Number is invalid" << endl;
    } else { //전화번호 변경시 정렬이 무너질 수 있으므로 복사 -> 원본 제거 -> 복사본 수정 -> 복사본 삽입 (시간복잡도 불편,,,)
        target = target->clone(); //깊은복사
        list.remove(key);

        cout << "Current: " << target->toStringForPrint() << endl;
        cout << target->getModifyMessage() << endl;
        target->modify(cin);
        cout << "<UPDATE> " << target->toStringForPrint() << endl;

        list.addAsc(target);
    }
}

void StudentManageApp::remove() {
    cout << "Input ID or Phone Number(XXX-XXXX-XXXX): ";
    MyString key;
    cin >> key;
    AdStudent* target = list.findByKey(key);

    if (target == nullptr) {
        cout << "<ERROR> ID or Phone Number is invalid" << endl;
    } else {
        cout << target->toStringForPrint() << " will be deleted. OK? [Y/N] ";
        char input;
        cin >> input;
        if (input == 'Y' || input == 'y') {
            cout << "<DELETE> " << target->toStringForPrint() << endl;
            list.remove(key);
        }
    }
}

void StudentManageApp::exit(const char* file) {
    isRunning = false;
    cout << "W/w to save changes to " << file << ", C/c otherwise: ";
    char input;
    cin >> input;
    if (input == 'W' || input == 'w') {
        savefile(file);
        cout << "--------- Save changes and Exit ---------" << endl;
    } else {
        cout << "--------- Exit without Saving ---------" << endl;
    }
}

//팩토리메소드---------------------------------
AdStudent *StudentManageApp::createStudentWithFile(ifstream& in) {
    MyString type;
    in >> type;

    if (type == GIFTED) {
        MyString key, name, middleSchoolName, course, tel, parentName, parentTel;
        in >> key >> name >> middleSchoolName >> course >> tel >> parentName >> parentTel;
        return new GiftedStudent(key, name, middleSchoolName, course, tel, parentName, parentTel);
    }

    if (type == LIFELONG) {
        MyString key, name, course, tel;
        int bill;
        in >> key >> name >> course >> bill >> tel;
        return new LifeLongStudent(key, name, course, bill, tel);
    }

    if (type == EMPLOYEE_EDU) {
        MyString key, name, companyName, position, course, tel;
        in >> key >> name >> companyName >> position >> course >> tel;
        return new EmployeeEduStudent(key, name, companyName, position, course, tel);
    }

    if (type == SHORT_TERM_EDU) {
        MyString key, name, course, department, tel;
        in >> key >> name >> course >> department >> tel;
        return new ShortTermEduStudent(key, name, course, department, tel);
    }

    return nullptr;
}

AdStudent *StudentManageApp::createStudentWithInput() {
    MyString type;
    cin >> type;

    if (type == GIFTED) {
        MyString key, name, middleSchoolName, course, tel, parentName, parentTel;
        cin >> key >> name >> middleSchoolName >> course >> tel >> parentName >> parentTel;
        return new GiftedStudent(key, name, middleSchoolName, course, tel, parentName, parentTel);
    }
    if (type == LIFELONG) {
        MyString key, name, course, tel;
        int bill;
        cin >> key >> name >> course >> bill >> tel;
        return new LifeLongStudent(key, name, course, bill, tel);
    }

    if (type == EMPLOYEE_EDU) {
        MyString name, companyName, position, course, tel;
        cin >> name >> companyName >> position >> course >> tel;
        MyString key = MyString(6);
        key += "E";
        key += itos(++EmployeeEduStudent::keyValue).padding(5, '0');
        return new EmployeeEduStudent(key, name, companyName, position, course, tel);
    }

    if (type == SHORT_TERM_EDU) {
        MyString name, course, department, tel;
        cin >> name >> course >> department >> tel;
        MyString key = MyString(6);
        key += "S";
        key += itos(++ShortTermEduStudent::keyValue).padding(5, '0');
        return new ShortTermEduStudent(key, name, course, department, tel);
    }

    return nullptr;
}
