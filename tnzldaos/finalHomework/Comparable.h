//
// Created by 김지환 on 11/29/26.
//

#ifndef CPP_HOMEWORK_COMPARABLE_H
#define CPP_HOMEWORK_COMPARABLE_H

template <typename T>
class Comparable {

public:
    virtual ~Comparable() = default;

protected: 
    virtual int compareByName(const T& object) = 0;
    virtual bool isSameCourse(const T& object) = 0;
    virtual bool isSameId(const T& object) = 0;
    virtual int compareByPhoneNumber(const T& object) = 0;
};

#endif //CPP_HOMEWORK_COMPARABLE_H
