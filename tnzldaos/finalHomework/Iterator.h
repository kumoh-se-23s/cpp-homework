//
// Created by 김지환 on 12/2/26.
//

#ifndef CPP_HOMEWORK_ITERATOR_H
#define CPP_HOMEWORK_ITERATOR_H

template <typename T>
class Iterator
{
public:
    Iterator() = default;

    virtual bool hasNext() const = 0;
    virtual T* next() const = 0;
};


#endif //CPP_HOMEWORK_ITERATOR_H
