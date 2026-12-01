#pragma once
#include "OwningLinkedList.h"


template<typename E>
OwningLinkedList<E>::OwningLinkedList()
    : m_head(nullptr), m_size(0) {
}

template<typename E>
OwningLinkedList<E>::OwningLinkedList(OwningLinkedList &&other) noexcept
    : m_head(other.m_head), m_size(other.m_size) {
    other.m_head = nullptr;
    other.m_size = 0;
}

template<typename E>
OwningLinkedList<E>::~OwningLinkedList() {
    this->clear();
}

template<typename E>
void OwningLinkedList<E>::add(E *element) {
    this->add_last(element);
}

template<typename E>
void OwningLinkedList<E>::add_first(E *element) {
    this->require_acquirable(element);
    DoubleConnectNode<E> *new_node = this->create_node(element);

    if (this->m_head == nullptr) {
        this->link_first_node(new_node);
    } else {
        link_before(this->m_head, new_node);
        this->m_head = new_node;
    }

    ++this->m_size;
}

template<typename E>
void OwningLinkedList<E>::add_last(E *element) {
    this->require_acquirable(element);
    DoubleConnectNode<E> *new_node = this->create_node(element);

    if (this->m_head == nullptr) {
        this->link_first_node(new_node);
    } else {
        link_before(this->m_head, new_node);
    }

    ++this->m_size;
}

template<typename E>
void OwningLinkedList<E>::insert(int index, E *element) {
    this->require_acquirable(element);

    if (index < 0 || index > this->m_size) {
        delete element;
        throw std::out_of_range("index out of range");
    }

    if (index == 0) {
        this->add_first(element);
        return;
    }

    if (index == this->m_size) {
        this->add_last(element);
        return;
    }

    DoubleConnectNode<E> *target_node = this->node_at(index);
    DoubleConnectNode<E> *new_node = this->create_node(element);
    link_before(target_node, new_node);

    ++this->m_size;
}

template<typename E>
void OwningLinkedList<E>::insert(E *element, const std::function<int(const E &left, const E &right)> &comparator) {
    this->require_acquirable(element);

    DoubleConnectNode<E> *new_node = this->create_node(element);

    if (this->m_head == nullptr) {
        this->link_first_node(new_node);
        ++this->m_size;

    } else {
        DoubleConnectNode<E> *insert_after = this->find_insert_after(*element, comparator);
        if (insert_after == nullptr) {
            link_before(this->m_head, new_node);
            this->m_head = new_node;
        } else {
            link_before(insert_after->next(), new_node);
        }
    }

    ++this->m_size;
}

template<typename E>
const E& OwningLinkedList<E>::peek(int index) const {
    this->require_valid_index(index);

    return this->node_at(index)->get();
}

template<typename E>
void OwningLinkedList<E>::set(int index, E *element) {
    require_non_null(element);

    if (index < 0 || index >= this->m_size) {
        if (!this->owns(element)) {
            delete element;
        }
        throw std::out_of_range("index out of range");
    }

    DoubleConnectNode<E> *target_node = this->node_at(index);
    if (target_node->holds(element)) {
        return;
    }

    this->require_acquirable(element);
    target_node->set(element);
}

template<typename E>
void OwningLinkedList<E>::remove(int index) {
    delete this->unlink(index);
}

template<typename E>
E* OwningLinkedList<E>::release(int index) {
    DoubleConnectNode<E> *removed_node = this->unlink(index);
    E *released_element = removed_node->release();
    delete removed_node;

    return released_element;
}

template<typename E>
void OwningLinkedList<E>::clear() {
    DoubleConnectNode<E> *current_node = this->m_head;

    for (int deleted_count = 0; deleted_count < this->m_size; ++deleted_count) {
        DoubleConnectNode<E> *next_node = current_node->next();
        delete current_node;
        current_node = next_node;
    }

    this->m_head = nullptr;
    this->m_size = 0;
}

template<typename E>
int OwningLinkedList<E>::size() const {
    return this->m_size;
}

template<typename E>
bool OwningLinkedList<E>::empty() const {
    return this->m_size == 0;
}

template<typename E>
bool OwningLinkedList<E>::contains(const E &object) const {
    return this->index_of([&object](const E &element) {
        return element == object;
    }) != -1;
}

template<typename E>
int OwningLinkedList<E>::index_of(const std::function<bool(const E &element)> &predicate) const {
    DoubleConnectNode<E> *current_node = this->m_head;

    for (int visited_index = 0; visited_index < this->m_size; ++visited_index) {
        if (predicate(current_node->get())) {
            return visited_index;
        }
        current_node = current_node->next();
    }

    return -1;
}

template<typename E>
void OwningLinkedList<E>::for_each(const std::function<void(const E &element)> &visit) const {
    DoubleConnectNode<E> *current_node = this->m_head;

    for (int visited_count = 0; visited_count < this->m_size; ++visited_count) {
        visit(current_node->get());
        current_node = current_node->next();
    }
}

template<typename E>
void OwningLinkedList<E>::for_each(const std::function<void(E &element)> &visit) {
    DoubleConnectNode<E> *current_node = this->m_head;

    for (int visited_count = 0; visited_count < this->m_size; ++visited_count) {
        visit(current_node->get());
        current_node = current_node->next();
    }
}

template<typename E>
OwningLinkedList<E>& OwningLinkedList<E>::operator=(OwningLinkedList &&other) noexcept {
    if (this == &other) {
        return *this;
    }

    OwningLinkedList moved_list = OwningLinkedList(static_cast<OwningLinkedList &&>(other));
    OwningLinkedList::swap(*this, moved_list);
    return *this;
}

template<typename E>
const E& OwningLinkedList<E>::operator[](int index) const {
    this->require_valid_index(index);
    return this->node_at(index)->get();
}

template<typename E>
E& OwningLinkedList<E>::operator[](int index) {
    this->require_valid_index(index);
    return this->node_at(index)->get();
}

template<typename E>
bool OwningLinkedList<E>::owns(const E *element) const {
    DoubleConnectNode<E> *current_node = this->m_head;

    for (int visited_count = 0; visited_count < this->m_size; ++visited_count) {
        if (current_node->holds(element)) {
            return true;
        }
        current_node = current_node->next();
    }

    return false;
}

template<typename E>
void OwningLinkedList<E>::require_acquirable(const E *element) const {
    require_non_null(element);

    if (this->owns(element)) {
        throw std::invalid_argument("element is already owned by this list");
    }
}

template<typename E>
void OwningLinkedList<E>::require_valid_index(int index) const {
    if (!(0 <= index && index < this->m_size)) {
        throw std::out_of_range("index out of range");
    }
}

template<typename E>
DoubleConnectNode<E>* OwningLinkedList<E>::create_node(E *element) {
    try {
        return new DoubleConnectNode<E>(element);
    } catch (...) {
        // 자연스럽게 써버리긴 했는데... 예외처리를 배웠으니깐 사용해도 되겠지..?
        delete element;
        throw;
    }
}

template<typename E>
DoubleConnectNode<E>* OwningLinkedList<E>::node_at(int index) const {
    DoubleConnectNode<E> *current_node = this->m_head;

    if (index < this->m_size / 2) {
        for (int moved_count = 0; moved_count < index; ++moved_count) {
            current_node = current_node->next();
        }
    } else {
        for (int moved_count = 0; moved_count < this->m_size - index; ++moved_count) {
            current_node = current_node->prev();
        }
    }

    return current_node;
}

template<typename E>
DoubleConnectNode<E>* OwningLinkedList<E>::unlink(int index) {
    this->require_valid_index(index);

    DoubleConnectNode<E> *removed_node = this->node_at(index);

    if (this->m_size == 1) {
        this->m_head = nullptr;
    } else {
        removed_node->prev()->set_next(removed_node->next());
        removed_node->next()->set_prev(removed_node->prev());

        if (removed_node == this->m_head) {
            this->m_head = removed_node->next();
        }
    }

    removed_node->set_next(nullptr);
    removed_node->set_prev(nullptr);
    --this->m_size;

    return removed_node;
}

template<typename E>
DoubleConnectNode<E>* OwningLinkedList<E>::find_insert_after(const E &element, const std::function<int(const E &left, const E &right)> &comparator) const {
    DoubleConnectNode<E> *current_node = this->m_head->prev();

    for (int visit_count = 0; visit_count < this->m_size; ++visit_count) {
        if (comparator(element, current_node->get()) >= 0) {
            return current_node;
        }

        current_node = current_node->prev();
    }

    return nullptr;
}

template<typename E>
void OwningLinkedList<E>::link_first_node(DoubleConnectNode<E> *new_node) {
    new_node->set_next(new_node);
    new_node->set_prev(new_node);
    this->m_head = new_node;
}

template<typename E>
void OwningLinkedList<E>::link_before(DoubleConnectNode<E> *target_node, DoubleConnectNode<E> *new_node) {
    DoubleConnectNode<E> *prev_node = target_node->prev();

    new_node->set_prev(prev_node);
    new_node->set_next(target_node);
    prev_node->set_next(new_node);
    target_node->set_prev(new_node);
}

template<typename E>
void OwningLinkedList<E>::swap(OwningLinkedList &left_list, OwningLinkedList &right_list) noexcept {
    DoubleConnectNode<E> *temp_head = left_list.m_head;
    left_list.m_head = right_list.m_head;
    right_list.m_head = temp_head;

    int temp_size = left_list.m_size;
    left_list.m_size = right_list.m_size;
    right_list.m_size = temp_size;
}
