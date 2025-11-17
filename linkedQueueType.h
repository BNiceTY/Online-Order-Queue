#ifndef H_linkedQueueType
#define H_linkedQueueType

#include <cassert>
#include "unorderedLinkedList.h"

using namespace std;

template <class Type>
class linkedQueueType : public unorderedLinkedList<Type>
{
public:
    // Queue interface
    bool isEmptyQueue() const;
    bool isFullQueue() const;

    void initializeQueue();

    Type front() const;
    Type back() const;

    void addQueue(const Type& queueElement);
    void deleteQueue();

};

// Empty if the underlying list is empty
template <class Type>
bool linkedQueueType<Type>::isEmptyQueue() const
{
    return this->isEmptyList();
}


template <class Type>
bool linkedQueueType<Type>::isFullQueue() const
{
    return false;
}

// Reset the queue to empty
template <class Type>
void linkedQueueType<Type>::initializeQueue()
{

    this->destroyList();
}

// Return the front element of the queue
template <class Type>
Type linkedQueueType<Type>::front() const
{
    assert(!isEmptyQueue());
    // linkedListType already has front()
    return linkedListType<Type>::front();
}

// Return the back element of the queue
template <class Type>
Type linkedQueueType<Type>::back() const
{
    assert(!isEmptyQueue());
    // linkedListType already has back()
    return linkedListType<Type>::back();
}

// Add to Queue
template <class Type>
void linkedQueueType<Type>::addQueue(const Type& queueElement)
{
    // Use insertLast from unorderedLinkedList
    this->insertLast(queueElement);
}

// Remove from Front of Queue
template <class Type>
void linkedQueueType<Type>::deleteQueue()
{
    if (isEmptyQueue())
    {
        cout << "Cannot remove from an empty queue." << endl;
        return;
    }
    Type frontItem = linkedListType<Type>::front();
    this->deleteNode(frontItem);
}

#endif
