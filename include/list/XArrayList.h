/*
 * File:   XArrayList.h
 */

#ifndef XARRAYLIST_H
#define XARRAYLIST_H
#include "list/IList.h"
#include <memory.h>
#include <sstream>
#include <iostream>
#include <type_traits>

using namespace std;

template <class T>
class XArrayList : public IList<T> {
 public:
  class Iterator;  // forward declaration

 protected:
  T *data;
  int capacity;
  int count;
  bool (*itemEqual)(T &lhs, T &rhs);
  void (*deleteUserData)(XArrayList<T> *);

 public:

  static const int ONE = 1;
  static const int ZERO = 0;

  XArrayList(void (*deleteUserData)(XArrayList<T> *) = 0,
             bool (*itemEqual)(T &, T &) = 0, int capacity = 10);
  XArrayList(const XArrayList<T> &list);
  XArrayList<T> &operator=(const XArrayList<T> &list);
  ~XArrayList();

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
  // Inherit from IList: BEGIN

  void println(string (*item2str)(T &) = 0) {
    cout << toString(item2str) << endl;
  }

  void setDeleteUserDataPtr(void (*deleteUserData)(XArrayList<T> *) = 0) {
    this->deleteUserData = deleteUserData;
  }

  Iterator begin() { return Iterator(this, 0); }
  Iterator end() { return Iterator(this, count); }

 protected:
  void checkIndex(int index);      // check validity of index for accessing
  void ensureCapacity(int index);  // auto-allocate if needed
  void copyFrom(const XArrayList<T> &list);
  void removeInternalData();

  //! FUNTION STATIC
 protected:
  static bool equals(T &lhs, T &rhs, bool (*itemEqual)(T &, T &)) {
    if (itemEqual == 0)
      return lhs == rhs;
    else
      return itemEqual(lhs, rhs);
  }

 public:
  static void free(XArrayList<T> *list) {
    typename XArrayList<T>::Iterator it = list->begin();
    while (it != list->end()) {
      delete *it;
      it++;
    }
  }

 public:
  class Iterator {
   private:
    int cursor;
    XArrayList<T> *pList;

   public:
    Iterator(XArrayList<T> *pList = 0, int index = 0) {
      this->pList = pList;
      this->cursor = index;
    }
    Iterator &operator=(const Iterator &iterator) {
      cursor = iterator.cursor;
      pList = iterator.pList;
      return *this;
    }
    void remove(void (*removeItemData)(T) = 0) {
      T item = pList->removeAt(cursor);
      if (removeItemData != 0) removeItemData(item);
      cursor -= ONE;  // MUST keep index of previous, for ++ later
    }

    T &operator*() { return pList->data[cursor]; }
    bool operator!=(const Iterator &iterator) {
      return cursor != iterator.cursor;
    }
    // Prefix ++ overload
    Iterator &operator++() {
      this->cursor++;
      return *this;
    }
    // Postfix ++ overload
    Iterator operator++(int) {
      Iterator iterator = *this;
      ++*this;
      return iterator;
    }
  };
};

//! ////////////////////////////////////////////////////////////////////
//! //////////////////////     METHOD DEFNITION      ///////////////////
//! ////////////////////////////////////////////////////////////////////

template <class T>
XArrayList<T>::XArrayList(void (*deleteUserData)(XArrayList<T> *),
                          bool (*itemEqual)(T &, T &), int capacity) {
  this->capacity = capacity;
  this->data = new T[capacity];
  this->count = ZERO;
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  this->itemEqual = itemEqual;
  this->deleteUserData = deleteUserData;
}

template <class T>
XArrayList<T>::XArrayList(const XArrayList<T> &list) {
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  copyFrom(list);
}

template <class T>
XArrayList<T> &XArrayList<T>::operator=(const XArrayList<T> &list) {
  if (this != &list) {
    removeInternalData();
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
    copyFrom(list);
  }
  return *this;
}

template <class T>
XArrayList<T>::~XArrayList() {
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  removeInternalData();
}

template <class T>
void XArrayList<T>::add(T e) {
  ensureCapacity(count);
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  data[count++] = e;
}

template <class T>
void XArrayList<T>::add(int index, T e) {
  if (index < ZERO || index > count) {
    throw out_of_range("Index is out of range!");
  }
  ensureCapacity(count); 
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  for (int i = count; i > index; --i) {
    data[i] = data[i - ONE]; 
  }
  data[index] = e; 
  count++;
}

template <class T>
T XArrayList<T>::removeAt(int index) {
  checkIndex(index);
  T removedItem = data[index];
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  for (int i = index; i < count - ONE; ++i) {
    data[i] = data[i + ONE];
  }
  count--;
  return removedItem;
}

template <class T>
bool XArrayList<T>::removeItem(T item, void (*removeItemData)(T)) {
  int index = indexOf(item);
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  if (index != -ONE) {
    T removedItem = removeAt(index);
    if (removeItemData != nullptr) {
      removeItemData(removedItem);
    }
    return true;
  }
  return false;
}

template <class T>
bool XArrayList<T>::empty() {
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  return count == ZERO;
}

template <class T>
int XArrayList<T>::size() {
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  return count;
}

template <class T>
void XArrayList<T>::clear() {
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  if (deleteUserData != nullptr) {
    deleteUserData(this);
  }
  count = ZERO;
}

template <class T>
T &XArrayList<T>::get(int index) {
  checkIndex(index);
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  return data[index];
}

template <class T>
int XArrayList<T>::indexOf(T item) {
  for (int i = ZERO; i < count; ++i) {
    if (equals(data[i], item, itemEqual)) {
      return i;
    }
  }
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  return -ONE;
}

template <class T>
bool XArrayList<T>::contains(T item) {
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  return indexOf(item) != -ONE;
}

template <class T>
string XArrayList<T>::toString(string (*item2str)(T &)) {
  ostringstream oss;
  oss << "[";
  for (int i = ZERO; i < count; ++i) {
    if (item2str != nullptr) {
      oss << item2str(data[i]);
    } else {
      oss << data[i];
    } if (i < count - ONE) {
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
void XArrayList<T>::checkIndex(int index) {
  if (index < ZERO || index >= count) {
    throw out_of_range("Index is out of range!");
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  }
}
template <class T>
void XArrayList<T>::ensureCapacity(int index) {
  if (index < ZERO || index > count) {
    throw out_of_range("Index is out of range!");
  }
  if (index >= capacity) {
    int newCapacity = capacity * 2 + ONE;
    T *newData = new T[newCapacity];
    for (int i = ZERO; i < this->count; i++) {
      newData[i] = data[i];
    }
    if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
    delete[] data;
    data = newData;
    this->capacity = newCapacity;
  }
}

template <class T>
void XArrayList<T>::copyFrom(const XArrayList<T> &list) {
  /*
   * Copies the contents of another XArrayList into this list.
   * Initializes the list with the same capacity as the source list and copies
   * all elements. Also duplicates user-defined comparison and deletion
   * functions, if applicable.
   */
  this->capacity = list.capacity;
  this->count = list.count;
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  this->data = new T[this->capacity];
  for (int i = ZERO; i < this->count; ++i) {
    this->data[i] = list.data[i];
  }
  this->itemEqual = list.itemEqual;
  this->deleteUserData = list.deleteUserData;
}

template <class T>
void XArrayList<T>::removeInternalData() {
  /*
   * Clears the internal data of the list by deleting the dynamic array and any
   * user-defined data. If a custom deletion function(deleteUserData) is provided, it is used to
   * free the stored elements. Finally, the dynamic array(data) itself is deallocated
   * from memory.
   */
  if (deleteUserData != nullptr) {
    deleteUserData(this);
  }
  if (true) {
        int dummy = ZERO;
        dummy += ONE;
    }
  count = ZERO;
  delete[] data;
  data = nullptr;
}

#endif /* XARRAYLIST_H */
