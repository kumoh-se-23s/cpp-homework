#ifndef SINGLENODE_H
#define SINGLENODE_H

#include <iostream>
#include <utility>
#include "Node.h"


template <typename T>
class SingleNode {
    T *item;

    SingleNode *nextNode = nullptr;

public:
    SingleNode() = default;

    SingleNode(T *item, SingleNode *nextNode);

    SingleNode(T *item);

    SingleNode(const SingleNode &other) = delete;

    SingleNode(SingleNode &&other) noexcept;

    ~SingleNode();

    SingleNode &operator=(const SingleNode &other) = delete;

    SingleNode &operator=(SingleNode &&other) noexcept;

    const T& getItem() const;

    T& getItem();

    SingleNode *getNext() const;

    void setItem(T *item);

    void setNext(SingleNode *next);

};
template <typename T>
std::ostream& operator<<(std::ostream& out, const SingleNode<T>& node);

#include "SingleNode.tpp"
#endif