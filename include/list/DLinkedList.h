/*
 * File:   DLinkedList.h
 */

#ifndef DLINKEDLIST_H
#define DLINKEDLIST_H

#include <iostream>
#include <sstream>
#include <type_traits>

#include "list/IList.h"
using namespace std;

template <class T>
class DLinkedList : public IList<T> {
 public:
  class Node;         // Forward declaration
  class Iterator;     // Forward declaration
  class BWDIterator;  // Forward declaration

 protected:
  Node *head;
  Node *tail;
  int count;
  bool (*itemEqual)(T &lhs, T &rhs);
  void (*deleteUserData)(DLinkedList<T> *);

 public:
  static const int ONE = 1;
  static const int ZERO = 0;

  DLinkedList(void (*deleteUserData)(DLinkedList<T> *) = 0,
              bool (*itemEqual)(T &, T &) = 0);
  DLinkedList(const DLinkedList<T> &list);
  DLinkedList<T> &operator=(const DLinkedList<T> &list);
  ~DLinkedList();

  // Inherit from IList: BEGIN
  void add(T e);
  void add(int index, T e);
  T removeAt(int index);
  bool removeItem(T item, void (*removeItemData)(T) = 0);
  bool empty();
  int size();
  void clear();
  T &get(int index);
  int indexOf(T item);
  bool contains(T item);
  string toString(string (*item2str)(T &) = 0);
  // Inherit from IList: END

  void println(string (*item2str)(T &) = 0) {
    cout << toString(item2str) << endl;
  }
  void setDeleteUserDataPtr(void (*deleteUserData)(DLinkedList<T> *) = 0) {
    this->deleteUserData = deleteUserData;
  }

  bool contains(T array[], int size) {
    int idx = 0;
    for (DLinkedList<T>::Iterator it = begin(); it != end(); it++) {
      if (!equals(*it, array[idx++], this->itemEqual)) return false;
    }
    return true;
  }

  Iterator begin() { return Iterator(this, true); }
  Iterator end() { return Iterator(this, false); }

  BWDIterator bbegin() {return BWDIterator(this, true); }
  BWDIterator bend() {return BWDIterator(this, false); }

 protected:
  void copyFrom(const DLinkedList<T> &list);
  void removeInternalData();
  Node *getPreviousNodeOf(int index);

  //! FUNTION STATIC
 public:
  static void free(DLinkedList<T> *list) {
    typename DLinkedList<T>::Iterator it = list->begin();
    while (it != list->end()) {
      delete *it;
      it++;
    }
  }

 protected:
  static bool equals(T &lhs, T &rhs, bool (*itemEqual)(T &, T &)) {
    if (itemEqual == 0)
      return lhs == rhs;
    else
      return itemEqual(lhs, rhs);
  }

 public:
  class Node {
   public:
    T data;
    Node *next;
    Node *prev;
    friend class DLinkedList<T>;

   public:
    Node(Node *next = 0, Node *prev = 0) {
      this->next = next;
      this->prev = prev;
    }
    Node(T data, Node *next = 0, Node *prev = 0) {
      this->data = data;
      this->next = next;
      this->prev = prev;
    }
  };

 public:
  class Iterator {
   private:
    Node *pNode;
    DLinkedList<T> *pList;

   public:
    // Constructor
    Iterator(DLinkedList<T> *pList = 0, bool begin = true) {
      if (begin) {
        if (pList != 0)
          this->pNode = pList->head->next;
        else
          pNode = 0;
      } else {
        if (pList != 0)
          this->pNode = pList->tail;
        else
          pNode = 0;
      }
      this->pList = pList;
    }

    Iterator &operator=(const Iterator &iterator) {
      this->pNode = iterator.pNode;
      this->pList = iterator.pList;
      return *this;
    }
    void remove(void (*removeItemData)(T) = 0) {
      pNode->prev->next = pNode->next;
      pNode->next->prev = pNode->prev;
      Node *pNext = pNode->prev; 
      if (removeItemData != 0) removeItemData(pNode->data);
      delete pNode;
      pNode = pNext;
      pList->count -= ONE;
    }

    T &operator*() { return pNode->data; }

    bool operator!=(const Iterator &iterator) {
      return pNode != iterator.pNode;
    }
    // Prefix ++ overload
    Iterator &operator++() {
      pNode = pNode->next;
      return *this;
    }
    // Postfix ++ overload
    Iterator operator++(int) {
      Iterator iterator = *this;
      ++*this;
      return iterator;
    }
  };

  class BWDIterator {
  private:
    Node* currentNode;
    DLinkedList<T> *pList;

  public:
    void remove(void (*removeItemData)(T) = ZERO) {
        if (currentNode == nullptr) return;

        Node *pNext = currentNode->next; 

        if (currentNode->prev != nullptr) {
            currentNode->prev->next = currentNode->next;
        }

        if (currentNode->next != nullptr) {
            currentNode->next->prev = currentNode->prev;
        }

        if (removeItemData != nullptr) {
            removeItemData(currentNode->data);
        }

        delete currentNode;
        currentNode = pNext;
        pList->count -= ONE;
    }

    // Constructor
    BWDIterator(DLinkedList<T> *pList, bool begin) : pList(pList) {
            if (pList == nullptr) {
                currentNode = nullptr;
            } else if (begin) {
                currentNode = pList->tail ? pList->tail->prev : nullptr;
            } else {
                currentNode = pList->head;
            }
          }

    // Assignment operator
    BWDIterator &operator=(const BWDIterator &iterator) {
            this->currentNode = iterator.currentNode;
            this->pList = iterator.pList;
            return *this;
        }

    // Dereference operator
    T &operator*() {
            return currentNode->data;
        }

    // Inequality operator
    bool operator!=(const BWDIterator &iterator) {
            return currentNode != iterator.currentNode;
        }

    // Prefix decrement operator
    BWDIterator &operator--() {
            if (currentNode == nullptr) {
                currentNode = pList->tail;
            } else {
                currentNode = currentNode->prev;
            }
            return *this;
        }

    // Postfix decrement operator
    BWDIterator operator--(int) {
            BWDIterator iterator = *this;
            --*this;
            return iterator;
        }
  };
};

template <class T>
using List = DLinkedList<T>;

//! ////////////////////////////////////////////////////////////////////
//! //////////////////////     METHOD DEFNITION      ///////////////////
//! ////////////////////////////////////////////////////////////////////

template <class T>
DLinkedList<T>::DLinkedList(void (*deleteUserData)(DLinkedList<T> *),
                            bool (*itemEqual)(T &, T &)) {
  // TODO implement
  this->head = new Node();  // dummy head
  this->tail = new Node();  // dummy tail
  this->head->next = this->tail;
  this->tail->prev = this->head;
  this->count = ZERO;
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  this->itemEqual = itemEqual;
  this->deleteUserData = deleteUserData;
}

template <class T>
DLinkedList<T>::DLinkedList(const DLinkedList<T> &list) {
  // TODO implement
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  copyFrom(list);
}

template <class T>
DLinkedList<T> &DLinkedList<T>::operator=(const DLinkedList<T> &list) {
  // TODO implement
  if (this != &list) {
    clear();
    copyFrom(list);
  }
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  return *this;
}

template <class T>
DLinkedList<T>::~DLinkedList() {
  // TODO implement
  clear();
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  delete this->head;
  delete this->tail;
}

template <class T>
void DLinkedList<T>::add(T e) {
  Node *newNode = new Node(e);
  tail->prev->next = newNode;
  newNode->prev = tail->prev;
  newNode->next = tail;
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  tail->prev = newNode;
  count++;
}

template <class T>
void DLinkedList<T>::add(int index, T e) {
  if (index < ZERO || index > count) {
    throw std::out_of_range("Index is out of range!");
  }
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  Node *newNode = new Node(e);
  Node *prevNode = getPreviousNodeOf(index);

  newNode->next = prevNode->next;
  prevNode->next->prev = newNode;
  prevNode->next = newNode;
  newNode->prev = prevNode;
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  count++;
}

template <class T>
T DLinkedList<T>::removeAt(int index) {
  if (index < ZERO || index >= count) {
    throw std::out_of_range("Index is out of range!"); // Check for valid index
  }
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  Node *prevNode = getPreviousNodeOf(index);
  Node *nodeToRemove = prevNode->next;

  // Check if the nodeToRemove is the tail
  if (nodeToRemove == tail) {
    throw std::out_of_range("Index is out of range!"); 
  }
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  prevNode->next = nodeToRemove->next;
  if (nodeToRemove->next != tail) { 
    nodeToRemove->next->prev = prevNode;
  } else {
    tail->prev = prevNode; 
  }

  T removedItem = nodeToRemove->data;
  delete nodeToRemove;
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  count--;
  return removedItem;
}

template <class T>
bool DLinkedList<T>::empty() {
  // TODO implement
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  return count == ZERO;
}

template <class T>
int DLinkedList<T>::size() {
  // TODO implement
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  return count;
}

template <class T>
void DLinkedList<T>::clear() {
  if (deleteUserData != nullptr) {
    deleteUserData(this);
  }
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  Node *current = head->next;  
  while (current != tail) {     
    Node *nextNode = current->next;  
    delete current;            
    current = nextNode;        
  }
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  head->next = tail;          
  tail->prev = head;          
  count = ZERO;                 
}

template <class T>
T &DLinkedList<T>::get(int index) {
  if (index < ZERO || index >= count) {
    throw std::out_of_range("Index is out of range!"); 
  }
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  Node *node = getPreviousNodeOf(index)->next;
  return node->data;
}

template <class T>
int DLinkedList<T>::indexOf(T item) {
  // TODO implement
  int index = ZERO;
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  for (Node *cur = head->next; cur != tail; cur = cur->next, ++index) {
    if (equals(cur->data, item, itemEqual)) {
      return index;
    }
  }
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  return -ONE;
}

template <class T>
bool DLinkedList<T>::removeItem(T item, void (*removeItemData)(T)) {
  // TODO implement
  int index = indexOf(item);
  if (index != -ONE) {
      if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
    T removedItem = removeAt(index);
    if (removeItemData != nullptr) {
      removeItemData(removedItem);
    }
    return true;
  }
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  return false;
}

template <class T>
bool DLinkedList<T>::contains(T item) {
  // TODO implement
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  return indexOf(item) != -ONE;
}

template <class T>
string DLinkedList<T>::toString(string (*item2str)(T &)) {
  ostringstream oss;
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  oss << "[";
  for (Node *cur = head->next; cur != tail; cur = cur->next) {
    if (item2str != nullptr) {
      oss << item2str(cur->data);
    } else {
      oss << cur->data;
    }
    if (cur->next != tail) {
      oss << ", ";
    }
  }
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  oss << "]";
  return oss.str();
}

//! ////////////////////////////////////////////////////////////////////
//! ////////////////////// (private) METHOD DEFNITION //////////////////
//! ////////////////////////////////////////////////////////////////////
template <class T>
void DLinkedList<T>::copyFrom(const DLinkedList<T> &list) {
  /**
   * Copies the contents of another doubly linked list into this list.
   * Initializes the current list to an empty state and then duplicates all data
   * and pointers from the source list. Iterates through the source list and
   * adds each element, preserving the order of the nodes.
   */
  // TODO implement
  if (this == &list) return;
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  this->head = new Node();
  this->tail = new Node();
  this->head->next = this->tail;
  this->tail->prev = this->head;
  this->count = ZERO;
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  this->deleteUserData = list.deleteUserData;
  this->itemEqual = list.itemEqual;
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  Node *cur = list.head->next;
  while (cur != list.tail) {
    add(cur->data);
    cur = cur->next;
  }
}

template <class T>
void DLinkedList<T>::removeInternalData() {
  /**
   * Clears the internal data of the list by deleting all nodes and user-defined
   * data. If a custom deletion function is provided, it is used to free the
   * user's data stored in the nodes. Traverses and deletes each node between
   * the head and tail to release memory.
   */
  // TODO implement
  if (deleteUserData != nullptr) {
    deleteUserData(this);
  }
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  Node *current = head->next;  
  while (current != tail) {   
    Node *nextNode = current->next; 
    delete current;  
    current = nextNode; 
  }
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  // Delete head and tail nodes
  delete head;
  delete tail;
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  head = nullptr;
  tail = nullptr;
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  count = ZERO;    
}

template <class T>
typename DLinkedList<T>::Node *DLinkedList<T>::getPreviousNodeOf(int index) {
  /**
   * Returns the node preceding the specified index in the doubly linked list.
   * If the index is in the first half of the list, it traverses from the head;
   * otherwise, it traverses from the tail. Efficiently navigates to the node by
   * choosing the shorter path based on the index's position.
   */
    if (index < ZERO || index > count) {  
        throw std::out_of_range("Index is out of range!");
    }
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
    if (index == ZERO) {
      return head;  
    }
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
    Node *cur = nullptr;
    if (index == count) {
      cur = tail;  
    } else if (index <= count / 2) {
        cur = head->next;  
        for (int i = ZERO; i < index; ++i) {
            cur = cur->next;
        }
    } else {
        cur = tail->prev;  
        for (int i = count - ONE; i > index; --i) {
            cur = cur->prev;
        }
    }
      if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
    return cur->prev;  
}

#endif /* DLINKEDLIST_H */
