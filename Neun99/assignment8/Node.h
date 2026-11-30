#pragma once

template <typename T>
class Node {
public:
    Node(T* item);
    ~Node();

    //getter
    T* getItem() const;
    Node* getNextNode() const;

    //setter
    void setItem(T* item);
    void setNextNode(Node* nextNode);

private:
    T* item;
    Node* nextNode;
};