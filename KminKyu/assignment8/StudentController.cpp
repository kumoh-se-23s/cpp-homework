#include "MyString.h"
#include "StudentController.h"

StudentController::StudentController() {
    this->studentList = SinglyLinkedList<AdStudent>();
}


StudentController::StudentController(StudentController &&other) noexcept {
    this->studentList = std::move(other.studentList);
}

StudentController & StudentController::operator=(StudentController &&other) noexcept {
    if (this != &other) {
        this->studentList = std::move(other.studentList);
    }
    return *this;
}

bool StudentController::insert(AdStudent *adstudent) {
    if (studentList.find(*adstudent) != nullptr) {
        return false;
    }

    studentList.add(adstudent);
    return true;

}

const MyArrayList<AdStudent*> StudentController::findByCourse(const MyString &course) const {
    
}

AdStudent *StudentController::findByKey(const MyString &studentKey) const {
}

bool StudentController::update(AdStudent *adStudent, const MyString &input) {
    MyArrayList<MyString> splitString = input.split();

    if (splitString.getSize() != adStudent->getUpdateFieldCount()) {
        return false;
    }

    adStudent->update(splitString);

    return 1;
}

void StudentController::remove(AdStudent* adStudent) {
    studentList.remove(*adStudent);

}

MyString StudentController::toFileString() const {
}

void StudentController::print(std::ostream &out) const {
    out << studentList;
}


std::ostream & operator<<(std::ostream &out, const StudentController& studentController) {
    studentController.print(out);
    return out;
}
