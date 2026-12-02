#include <iostream>

#include "ManageStudentApp.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <file>\n";
        return 1;
    }

    ManageStudentApp app(argv[1]);
    app.run();

    return 0;
}
