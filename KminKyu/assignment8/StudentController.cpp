#include "MyString.h"
#include "StudentController.h"

#include "SinglyLinkedListIterator.h"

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

MyArrayList<AdStudent*> StudentController::findByCourse(const MyString &course) const {
    MyArrayList<AdStudent*> result;
    SinglyLinkedListIterator<AdStudent> iterator = SinglyLinkedListIterator(studentList.getHead());
    while (iterator.hasNext()) {
        AdStudent* now = iterator.peekItem();
        if (now->getCourse() == course) {
            result.append(now);
        }
        iterator.getNext();
    }
    return result;

}

AdStudent* StudentController::findByKey(const MyString &studentKey) const {
    AdStudent* result = nullptr;
    SinglyLinkedListIterator<AdStudent> iterator = SinglyLinkedListIterator(studentList.getHead());
    while (iterator.hasNext()) {
        AdStudent* now = iterator.peekItem();
        if (*now == studentKey) {
            result = now;
            if (now->getStudentId() == studentKey) {
                break;
            }
        }
        iterator.getNext();

    }
    return result;
}

AdStudent* StudentController::update(AdStudent* adStudent, const MyArrayList<MyString>& inputs) {
    AdStudent* modifyStudent = adStudent->clone();
    modifyStudent->update(inputs);
    bool isExist = false;
    SinglyLinkedListIterator<AdStudent> iterator = SinglyLinkedListIterator(studentList.getHead());
    while (iterator.hasNext()) {
        if (
            modifyStudent->getStudentId() != iterator.peekItem()->getStudentId()
            && modifyStudent->getStudentTel() == iterator.peekItem()->getStudentTel()
        ) {
            isExist = true;
            break;
        }
        iterator.getNext();
    }
    if (isExist) {
        delete modifyStudent;
        return adStudent;
    } else {
        studentList.remove(*adStudent);
        studentList.add(modifyStudent);
        return modifyStudent;
    }
}

void StudentController::remove(AdStudent* adStudent) {
    studentList.remove(*adStudent);

}

MyString StudentController::toFileString() const {
    MyString result = MyString();
    SinglyLinkedListIterator<AdStudent> iterator = SinglyLinkedListIterator(studentList.getHead());
    while (iterator.hasNext()) {
        result +=  iterator.peekItem()->toFileString();
        iterator.getNext();
    }
    return result;
}

void StudentController::print(std::ostream &out) const {
    out << studentList;
}


std::ostream & operator<<(std::ostream &out, const StudentController& studentController) {
    studentController.print(out);
    return out;
}
