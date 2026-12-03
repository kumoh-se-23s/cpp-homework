#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "MyArrayList.h"
#include "MyString.h"
#include "SingleNode.h"
#include "SinglyLinkedList.h"
#include "SinglyLinkedListIterator.h"

// =====================================================================
// 1. MyArrayList<T> 테스트
// =====================================================================

TEST(MyArrayListTest, DefaultCapacityAppendAndResize) {
    MyArrayList<int> list;
    EXPECT_EQ(0, list.getSize());
    EXPECT_EQ(8, list.getCapacity());

    for (int i = 0; i < 20; ++i) {
        list.append(i * 10);
    }

    EXPECT_EQ(20, list.getSize());
    EXPECT_EQ(32, list.getCapacity()); // 8 -> 16 -> 32
    EXPECT_EQ(0, list.at(0));
    EXPECT_EQ(190, list.at(19));
}

TEST(MyArrayListTest, ConstVsNonConstOutOfRangeBehavior) {
    MyArrayList<MyString> list(4);
    list.append(MyString("first"));

    // non-const at(): 범위 밖이면 기본 생성자 T() 반환
    EXPECT_EQ(MyString(""), list.at(-1));
    EXPECT_EQ(MyString(""), list.at(1));

    // const at(): 범위 밖이면 std::out_of_range 예외 발생
    const MyArrayList<MyString> &constRef = list;
    EXPECT_EQ(MyString("first"), constRef.at(0));
    EXPECT_THROW(constRef.at(-1), std::out_of_range);
    EXPECT_THROW(constRef.at(1), std::out_of_range);
}

TEST(MyArrayListTest, CopyMoveClearAndStreamOutput) {
    MyArrayList<MyString> original;
    original.append(MyString("alpha"));
    original.append(MyString("beta"));

    MyArrayList<MyString> copied(original);
    EXPECT_EQ(2, copied.getSize());
    EXPECT_EQ(MyString("alpha"), copied.at(0));
    EXPECT_EQ(MyString("beta"), copied.at(1));

    MyArrayList<MyString> assigned;
    assigned = original;
    EXPECT_EQ(2, assigned.getSize());
    EXPECT_EQ(MyString("alpha"), assigned.at(0));

    // 자기 대입
    MyArrayList<MyString> &alias = assigned;
    assigned = alias;
    EXPECT_EQ(2, assigned.getSize());

    std::ostringstream oss;
    oss << original;
    EXPECT_EQ("alpha\nbeta\n", oss.str());

    MyArrayList<MyString> moved(std::move(original));
    EXPECT_EQ(2, moved.getSize());
    EXPECT_EQ(0, original.getSize());

    moved.clear();
    EXPECT_EQ(0, moved.getSize());
}

// =====================================================================
// 2. SingleNode<T> 테스트
// =====================================================================

TEST(SingleNodeTest, OwnershipLinkAndMoveOperations) {
    auto *node2 = new SingleNode<MyString>(new MyString("second"));
    auto *node1 = new SingleNode<MyString>(new MyString("first"), node2);

    EXPECT_EQ(MyString("first"), *node1->getItem());
    EXPECT_EQ(node2, node1->getNext());

    const SingleNode<MyString> *constNode = node1;
    EXPECT_EQ(MyString("first"), *constNode->getItem());

    // 이동 생성자 (소유권 이전 후 node1은 nullptr)
    SingleNode<MyString> moved(std::move(*node1));
    EXPECT_EQ(MyString("first"), *moved.getItem());
    EXPECT_EQ(node2, moved.getNext());
    EXPECT_EQ(nullptr, node1->getItem());
    EXPECT_EQ(nullptr, node1->getNext());

    // 이동 대입 연산자 (기존 "old"는 delete 되고 "first" 소유권 이전)
    SingleNode<MyString> moveAssigned(new MyString("old"));
    moveAssigned = std::move(moved);
    EXPECT_EQ(MyString("first"), *moveAssigned.getItem());
    EXPECT_EQ(node2, moveAssigned.getNext());
    EXPECT_EQ(nullptr, moved.getItem());

    // setNext 및 operator<<
    moveAssigned.setNext(nullptr);
    EXPECT_EQ(nullptr, moveAssigned.getNext());

    std::ostringstream oss;
    oss << moveAssigned;
    EXPECT_FALSE(oss.str().empty());

    delete node1;
    delete node2;
}

// =====================================================================
// 3. SinglyLinkedList<T> & SinglyLinkedListIterator<T> 테스트
// =====================================================================

TEST(SinglyLinkedListTest, MaintainsSortedOrderOnInsert) {
    SinglyLinkedList<MyString> list;
    EXPECT_EQ(0, list.getSize());
    EXPECT_EQ(nullptr, list.getHead());

    list.add(new MyString("Charlie"));
    list.add(new MyString("Alice"));
    list.add(new MyString("Bob"));
    list.add(new MyString("Alice"));

    EXPECT_EQ(4, list.getSize());

    std::ostringstream oss;
    oss << list;
    EXPECT_EQ("Alice\nAlice\nBob\nCharlie\n", oss.str());
}

TEST(SinglyLinkedListTest, HeadConstructorAddChainAndNullptr) {
    SinglyLinkedList<int> emptyFromNull(nullptr);
    EXPECT_EQ(0, emptyFromNull.getSize());
    EXPECT_EQ(nullptr, emptyFromNull.getHead());
    EXPECT_EQ(nullptr, emptyFromNull.add(static_cast<SingleNode<int> *>(nullptr)));

    // 기존 연결된 노드 체인으로 리스트 생성
    auto *c2 = new SingleNode<int>(new int(20));
    auto *c1 = new SingleNode<int>(new int(10), c2);
    SinglyLinkedList<int> fromHead(c1);
    EXPECT_EQ(2, fromHead.getSize());

    // 정렬되지 않은 노드 체인을 add(SingleNode*)로 한 번에 삽입
    SinglyLinkedList<int> list;
    auto *n3 = new SingleNode<int>(new int(30));
    auto *n1 = new SingleNode<int>(new int(10), n3);
    auto *n2 = new SingleNode<int>(new int(20), n1);

    list.add(n2);
    EXPECT_EQ(3, list.getSize());

    std::ostringstream oss;
    oss << list;
    EXPECT_EQ("10\n20\n30\n", oss.str());
}

TEST(SinglyLinkedListTest, FindRemoveAndClear) {
    SinglyLinkedList<MyString> list;
    list.add(new MyString("Adam"));
    list.add(new MyString("Ben"));
    list.add(new MyString("Cathy"));

    const SinglyLinkedList<MyString> &constList = list;
    ASSERT_NE(nullptr, constList.find(MyString("Ben")));
    EXPECT_EQ(MyString("Ben"), *constList.find(MyString("Ben"))->getItem());
    ASSERT_NE(nullptr, list.find(MyString("Cathy")));
    EXPECT_EQ(nullptr, list.find(MyString("Nobody")));

    // 없는 원소, 첫 원소, 마지막 원소 삭제
    EXPECT_FALSE(list.remove(MyString("Nobody")));
    EXPECT_TRUE(list.remove(MyString("Adam")));
    EXPECT_EQ(2, list.getSize());
    EXPECT_TRUE(list.remove(MyString("Cathy")));
    EXPECT_EQ(1, list.getSize());
    EXPECT_EQ(MyString("Ben"), *list.getHead()->getItem());

    list.clear();
    EXPECT_EQ(0, list.getSize());
    EXPECT_EQ(nullptr, list.getHead());
    EXPECT_FALSE(list.remove(MyString("Ben")));
}

TEST(SinglyLinkedListTest, MoveSemantics) {
    SinglyLinkedList<MyString> source;
    source.add(new MyString("B"));
    source.add(new MyString("A"));

    SinglyLinkedList<MyString> moved(std::move(source));
    EXPECT_EQ(2, moved.getSize());
    EXPECT_EQ(0, source.getSize());
    EXPECT_EQ(nullptr, source.getHead());

    SinglyLinkedList<MyString> target;
    target.add(new MyString("Z"));
    target = std::move(moved);
    EXPECT_EQ(2, target.getSize());
    EXPECT_EQ(0, moved.getSize());
}

TEST(SinglyLinkedListIteratorTest, TraversesAllElementsSafely) {
    SinglyLinkedList<MyString> list;
    list.add(new MyString("C"));
    list.add(new MyString("A"));
    list.add(new MyString("B"));

    SinglyLinkedListIterator<MyString> it(list.getHead());
    MyArrayList<MyString> collected;
    while (it.hasNext()) {
        collected.append(*it.peekItem());
        it.getNext();
    }

    ASSERT_EQ(3, collected.getSize());
    EXPECT_EQ(MyString("A"), collected.at(0));
    EXPECT_EQ(MyString("B"), collected.at(1));
    EXPECT_EQ(MyString("C"), collected.at(2));

    // 끝을 지난 후 getNext() 호출해도 안전해야 함
    it.getNext();
    EXPECT_FALSE(it.hasNext());
}
