#include "ManageStudentApp.h"

#include <iostream>
#include <limits>

#include "core/student/io/StudentFile.h"
#include "core/student/io/StudentPrinter.h"
#include "core/student/io/StudentReader.h"
#include "core/student/format/StudentModifier.h"

namespace {
    const char *BORDER = "*********************************************";
    const char *MENU = "[1] View all / [2] Search / [3] Insert New / [4] Modify / [5] Delete / [6] Exit : ";
    const char *KEY_PROMPT = "Input ID or Phone Number(XXX-XXXX-XXXX): ";
}

ManageStudentApp::ManageStudentApp(const char *file_path)
    : m_file_path(file_path), m_is_running(true) {
}

bool ManageStudentApp::run() {
    this->load();

    std::cout << BORDER << '\n';
    std::cout << "--------- AdStudent List ---------\n";
    this->view_all();

    MyString command;

    while (this->m_is_running && this->input_command(command)) {
        bool is_success = true;

        switch (resolve_command(command)) {
            case '1':
                is_success = this->view_all();
                break;
            case '2':
                is_success = this->search();
                break;
            case '3':
                is_success = this->insert();
                break;
            case '4':
                is_success = this->modify();
                break;
            case '5':
                is_success = this->remove();
                break;
            case '6':
                is_success = this->quit();
                break;
            default:
                print_error("Unknown command");
                break;
        }

        if (!is_success) {
            break;
        }
    }

    std::cout << BORDER << '\n';

    return true;
}

int ManageStudentApp::compare(const AdStudent &left, const AdStudent &right) {
    if (left < right) {
        return -1;
    }

    return right < left ? 1 : 0;
}

char ManageStudentApp::resolve_command(const MyString &command) {
    return command.length() == 1 ? command[0] : '?';
}

bool ManageStudentApp::input_command(MyString &command) {
    std::cout << '\n' << MENU;

    if (!(std::cin >> command)) {
        this->m_is_running = false;
        return false;
    }

    return true;
}

bool ManageStudentApp::input_key(MyString &key) {
    std::cout << KEY_PROMPT;

    return static_cast<bool>(std::cin >> key);
}

int ManageStudentApp::find_index(const MyString &key) const {
    return this->m_students.index_of([&key](const AdStudent &student) {
        return student == key;
    });
}

void ManageStudentApp::print_student(const AdStudent &student) {
    StudentPrinter printer(std::cout);
    student.accept(printer);
}

void ManageStudentApp::print_error(const char *message) {
    std::cout << "<ERROR> " << message << '\n';
}

void ManageStudentApp::load() {
    StudentFile(this->m_file_path).load([this](AdStudent *student) {
        this->m_students.insert(student, compare);
    });
}

bool ManageStudentApp::view_all() const {
    this->m_students.for_each([](const AdStudent &student) {
        print_student(student);
        std::cout << '\n';
    });

    return true;
}

bool ManageStudentApp::search() const {
    std::cout << "Input Course : ";

    MyString course;
    if (!(std::cin >> course)) {
        return false;
    }

    this->m_students.for_each([&course](const AdStudent &student) {
        if (student.course() == course) {
            print_student(student);
            std::cout << '\n';
        }
    });

    return true;
}

bool ManageStudentApp::insert() {
    std::cout << "Input: ";

    AdStudent *created = StudentReader().create(std::cin);
    if (created == nullptr) {
        if (!std::cin) {
            return false;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        print_error("Unknown course type.");
        return true;
    }

    if (this->m_students.contains(*created)) {
        print_error("The same ID already exists.");
        created->release_uid();
        delete created;
        return true;
    }

    this->m_students.insert(created, compare);

    std::cout << "<INSERT> ";
    print_student(*created);
    std::cout << '\n';

    return true;
}

bool ManageStudentApp::modify() {
    MyString key;
    if (!input_key(key)) {
        return false;
    }

    int index = this->find_index(key);
    if (index < 0) {
        print_error("ID or Phone Number is invalid");
        return true;
    }

    std::cout << "Current: ";
    print_student(this->m_students[index]);
    std::cout << '\n';

    StudentModifier modifier(std::cin, std::cout);
    this->m_students[index].accept(modifier);

    AdStudent *modified = modifier.modified();
    if (!std::cin) {
        delete modified;
        return false;
    }

    this->m_students.remove(index);
    this->m_students.insert(modified, compare);

    std::cout << "<UPDATE> ";
    print_student(*modified);
    std::cout << '\n';

    return true;
}

bool ManageStudentApp::remove() {
    MyString key;
    if (!input_key(key)) {
        return false;
    }

    int index = this->find_index(key);
    if (index < 0) {
        print_error("ID or Phone Number is invalid");
        return true;
    }

    const AdStudent &target = this->m_students[index];
    print_student(target);
    std::cout << " will be deleted. OK? [Y/N] ";

    MyString answer;
    if (!(std::cin >> answer)) {
        return false;
    }

    char choice = resolve_command(answer);
    if (choice != 'Y' && choice != 'y') {
        return true;
    }

    std::cout << "<DELETE> ";
    print_student(target);
    std::cout << '\n';

    target.release_uid();
    this->m_students.remove(index);

    return true;
}

bool ManageStudentApp::quit() {
    this->m_is_running = false;

    MyString answer;

    std::cout << "W/w to save changes to " << this->m_file_path << ", C/c otherwise: ";
    while (std::cin >> answer) {
        char choice = resolve_command(answer);

        if (choice == 'W' || choice == 'w') {
            StudentFile(this->m_file_path).save(this->m_students);
            std::cout << "--------- Save changes and Exit ---------\n";
            return true;
        }

        if (choice == 'C' || choice == 'c') {
            std::cout << "--------- Exit without Saving ---------\n";
            return true;
        }

        std::cout << "W/w to save changes to " << this->m_file_path << ", C/c otherwise: ";
    }

    return false;
}
