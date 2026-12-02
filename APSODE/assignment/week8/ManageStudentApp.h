#ifndef CPP_HOMEWORK_WEEK8_MANAGESTUDENTAPP_H
#define CPP_HOMEWORK_WEEK8_MANAGESTUDENTAPP_H

#include "base/list/linked_list/OwningLinkedList.h"
#include "base/string/MyString.h"
#include "core/student/AdStudent.h"

class ManageStudentApp {
    const char *m_file_path;
    bool m_is_running;
    OwningLinkedList<AdStudent> m_students;

    public:
        explicit ManageStudentApp(const char *file_path);

        ManageStudentApp(const ManageStudentApp &other) = delete;

        ManageStudentApp& operator=(const ManageStudentApp &other) = delete;


        bool run();

    private:
        static int compare(const AdStudent &left, const AdStudent &right);

        static char resolve_command(const MyString &command);

        bool input_command(MyString &command);

        static bool input_key(MyString &key);

        [[nodiscard]] int find_index(const MyString &key) const;

        static void print_student(const AdStudent &student);

        static void print_error(const char *message);

        void load();

        bool view_all() const;

        bool search() const;

        bool insert();

        bool modify();

        bool remove();

        bool quit();
};

#endif //CPP_HOMEWORK_WEEK8_MANAGESTUDENTAPP_H
