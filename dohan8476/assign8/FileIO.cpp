#include "FileIO.h"
#include <fstream>

#include "StudentFactory.h"

using namespace std;

bool FileIO::loadFile(const char* filename, SinglyLinkedList<AdStudent>& list) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        return false;
    }

    MyString adStudent;
    while (fin >> adStudent) {
        AdStudent* student = StudentFactory::createFromStream(adStudent, fin);
        if (student != nullptr) {
            list.insertAscend(student);
        }
    }

    fin.close();
    return true;
}

bool FileIO::saveFile(const char* filename, const SinglyLinkedList<AdStudent>& list) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        return false;
    }

    SinglyNode<AdStudent>* curr = list.getHead();
    while (curr != nullptr) {
        fout << curr->getData()->toFileFormatString() << endl;
        curr = curr->getNext();
    }

    fout.close();
    return true;
}