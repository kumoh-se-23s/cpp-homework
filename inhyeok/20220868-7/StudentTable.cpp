//
// Created by Merutilm on 10/28/26.
//

#include "StudentTable.h"

#include "StudentSingleLinkedList.h"
#include "DoubleNode.h"
#include "TeamMemberCircularLinkedList.h"
#include <fstream>

StudentTable::StudentTable() {
}

StudentTable::~StudentTable() {
    //noop
}

bool StudentTable::addStudent(Student student) {
    const int year = student.getYear();
    const MyString &groupId = student.getGroupId();
    RAIISharedPointer node = StudentNode(student);
    bool containsKey = false;
    auto ptr = RAIISharedPointer(DoubleNode(KeyValuePair<int, StudentSingleLinkedList>()));

    auto studentIt = studentList.begin();
    for (; studentIt.hasNext(); ++studentIt) {
        const int key = (*studentIt)->data.key;
        if (key == year) {
            ptr = *studentIt;
            containsKey = true;
            break;
        }
        if (key > year) break;
    }

    if (!containsKey) {
        ptr->data.key = year;
        if (studentList.getSize() == 0) {
            studentList.addFirst(ptr);
        } else if (studentIt.hasNext()) {
            studentList.insertBefore(*studentIt, ptr);
        } else {
            studentList.insertAfter(*--studentIt, ptr);
        }
        studentHashMap.put(year, ptr);
    }

    // ptr->data.value.addFirst(node);
    auto studentIt2 = ptr->data.value.begin();
    auto head = *studentIt2;
    if (*studentIt2 && (*studentIt2)->sameYearNext) {
        bool inserted = false;
        for (; (*studentIt2)->sameYearNext; ++studentIt2) {
            const int nextMemberNum = (*studentIt2)->sameYearNext->data.getNum();
            if (nextMemberNum == student.getNum()) {
                //duplicate member
                return false;
            }
            if (nextMemberNum > student.getNum()) {
                inserted = true;
                if (head->data.getNum() > student.getNum()) {
                    ptr->data.value.addFirst(node);
                }else {
                    ptr->data.value.insertAfter(*studentIt2, node);
                }
                break;
            }
        }
        if (!inserted) {
            ptr->data.value.insertAfter(*studentIt2, node);

        }
    }else {
        const int num = *studentIt2 ? (*studentIt2)->data.getNum() : INT_MAX;
        if (num == student.getNum()) {
            //duplicate member
            return false;
        }

        if (num > student.getNum()) {
            ptr->data.value.addFirst(node);
        }else {
            ptr->data.value.insertAfter(*studentIt2,node);
        }
    }



    KeyValuePair<MyString, TeamMemberCircularLinkedList> teamMemberList;
    KeyValuePair<MyString, TeamMemberCircularLinkedList> *teamMemberListPtr = &teamMemberList;
    containsKey = false;
    auto teamIt = teamList.begin();
    for (; teamIt.hasNext(); ++teamIt) {
        const MyString &key = (*teamIt)->data.key;
        if (key == groupId) {
            teamMemberListPtr = &(*teamIt)->data;
            containsKey = true;
            break;
        }
        if (key > groupId) break;
    }

    teamMemberListPtr->value.addFirst(node);

    if (!containsKey) {
        teamMemberListPtr->key = groupId;
        auto ptr = RAIISharedPointer(DoubleNode(std::move(*teamMemberListPtr)));
        if (teamList.getSize() == 0) {
            teamList.addFirst(ptr);
        } else if (teamIt.hasNext()) {
            teamList.insertBefore(*teamIt, ptr);
        } else {
            teamList.insertAfter(*--teamIt, ptr);
        }
        teamHashMap.put(groupId, ptr);
    }
    ++studentCount;
    return true;
}

void StudentTable::removeStudent(const int num) {
    const int year = num / 10000;

    auto studentPair = studentHashMap[year];
    RAIISharedPointer<StudentNode> n;
    if (studentPair) {
        RAIISharedPointer<StudentNode> pn;
        KeyValuePair<int, StudentSingleLinkedList> &entry = (*studentPair)->data;
        for (auto it2 = entry.value.begin(); it2.hasNext(); ++it2) {
            if ((*it2)->data.getNum() == num) {
                if (*it2 == entry.value.getHead()) {
                    n = *it2;
                    entry.value.removeFirst();
                }
                break;
            }
            pn = *it2;
        }
        if (pn) {
            n = pn->sameYearNext;
            entry.value.removeNext(pn);
        }

        if ((*studentPair)->data.value.getSize() == 0) {
            studentList.remove(*studentPair);
            studentHashMap.remove(year);
        }
    }

    if (!n) return;

    auto teamPair = teamHashMap[n->data.getGroupId()];
    if (teamPair) {
        KeyValuePair<MyString, TeamMemberCircularLinkedList> &entry = (*teamPair)->data;
        for (auto it2 = entry.value.begin(); it2.hasNext(); ++it2) {
            if ((*it2)->data.getNum() == num) {
                entry.value.remove(*it2);
                break;
            }
        }
        if ((*teamPair)->data.value.getSize() == 0) {
            teamList.remove(*teamPair);
            teamHashMap.remove(n->data.getGroupId());
        }
    }
    --studentCount;
}

MyString StudentTable::toString() const {
    MyString result;
    int min;
    int max;
    int teamCount;
    getStudentInfos(min, max, teamCount);
    result.append("[Year:");
    result.append(MyString::toString(min));
    result.append("~");
    result.append(MyString::toString(max));
    result.append("] [Student Count:");
    result.append(MyString::toString(studentCount));
    result.append("] [Group Count:");
    result.append(MyString::toString(teamCount));
    result.append("]\n");

    for (auto itl = studentList.begin(); itl.hasNext(); ++itl) {
        for (auto it = (*itl)->data.value.begin(); it.hasNext(); ++it) {
            Student &student = (*it)->data;
            MyString d = student.toString();
            result += d.getData();
            const MyString &teamId = student.getGroupId();

            if (teamId == Student::NO_GROUP) {
                result.append("()");
            } else {
                result.append("([");
                result.append(teamId);
                result.append("]");
                bool delim = false;
                auto teamPtr = &*it;
                do {
                    teamPtr = &(*teamPtr)->nextTeamMember;

                    if (*teamPtr != *it) {
                        if (delim) {
                            result.append(" - ");
                        } else {
                            result.append(" ");
                        }
                        result.append((*teamPtr)->data.toString());
                        delim = true;
                    }
                } while (*teamPtr != *it);

                result.append(")");
            }
            result.append('\n');
        }
    }

    return result;
}

void StudentTable::exportFile(const MyString &filename) const {
    std::ofstream out(filename.getData(), std::ios::trunc);
    int min;
    int max;
    int teamCount;
    getStudentInfos(min, max, teamCount);

    out << min << " " << max << "\n" << studentCount << " " << teamCount << "\n";
    for (auto itl = studentList.begin(); itl.hasNext(); ++itl) {
        for (auto it = (*itl)->data.value.begin(); it.hasNext(); ++it) {
            Student &student = (*it)->data;
            out << student.toFormatString() << "\n";
        }
    }
}

void StudentTable::getStudentInfos(int &min, int &max, int &teamCount) const {
    min = studentList.getHead() ? studentList.getHead()->data.key : 0;
    max = studentList.getHead() ? studentList.getHead()->prev->data.key : 0;
    teamCount = teamList.getSize();

    if (teamList.getSize() > 0 && teamList.getHead()->data.key == Student::NO_GROUP) {
        --teamCount;
    }
}
