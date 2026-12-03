template <typename T>
MyLinkedList<T>::~MyLinkedList()
{
    Node* prevNode = head;
    Node* currentNode = head;

    while (currentNode != nullptr)
    {
        prevNode = currentNode;
        currentNode = currentNode->next;

        delete prevNode->object;
        delete prevNode;
    }
}

template <typename T>
MyLinkedList<T>::MyLinkedList(const T* object)
{
    Node newNode = new Node(object);
    head = newNode;
}

template <typename T>
void MyLinkedList<T>::sortedInsert(T* object)
{
    Node* newNode = new Node(object);

    Node* prevNode = head;
    Node* currentNode = head;

    if (head == nullptr || *head->object > *object)
    {
        newNode->next = head;
        head = newNode;
        return;
    }

    while (currentNode != nullptr)
    {
        if (*currentNode->object > *object)
        {
            newNode->next = currentNode;
            prevNode->next = newNode;
            return;
        }

        prevNode = currentNode;
        currentNode = currentNode->next;
    }

    prevNode->next = newNode;
}

template <typename T>
T* MyLinkedList<T>::find(const string& input)
{
    Node* currentNode = head;

    while (currentNode != nullptr)
    {
        if (*currentNode->object == input)
        {
            return currentNode->object;
        }

        currentNode = currentNode->next;
    }

    return nullptr;
}

template <typename T>
void MyLinkedList<T>::deleteNode(const string& input)
{
    Node* prevNode = head;
    Node* currentNode = head;

    if (*head->object == input)
    {
        head = head->next;
        delete currentNode->object;
        delete currentNode;
        return;
    }

    while (currentNode != nullptr)
    {
        if (*currentNode->object == input)
        {
            prevNode->next = currentNode->next;
            delete currentNode->object;
            delete currentNode;
            return;
        }

        prevNode = currentNode;
        currentNode = currentNode->next;
    }
}

template <typename T>
MyLinkedList<T>::Iterator::Iterator(Node* currentNode) : currentNode(currentNode) {}

template <typename T>
typename MyLinkedList<T>::Iterator& MyLinkedList<T>::Iterator::operator++()
{
    currentNode = currentNode->next;
    return *this;
}

template <typename T>
T* MyLinkedList<T>::Iterator::operator*() const
{
    return currentNode->object;
}

template <typename T>
bool MyLinkedList<T>::Iterator::operator!=(const Iterator& iterator) const
{
    return currentNode != iterator.currentNode;
}

template <typename T>
typename MyLinkedList<T>::Iterator MyLinkedList<T>::begin() const
{
    return Iterator(head);
}

template <typename T>
typename MyLinkedList<T>::Iterator MyLinkedList<T>::end() const
{
    return Iterator(nullptr);
}
