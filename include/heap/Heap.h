/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/*
 * File:   Heap.h
 * Author: LTSACH
 *
 * Created on 22 August 2020, 18:18
 */

#ifndef HEAP_H
#define HEAP_H
#include <memory.h> // ltsach

#include <iomanip>
#include <iostream>
#include <string>
#include <sstream> // ltsach

#include "heap/IHeap.h" // ltsach
using namespace std;
/*
 * function pointer: int (*comparator)(T& lhs, T& rhs)
 *      compares objects of type T given in lhs and rhs.
 *      return: sign of (lhs - rhs)
 *              -1: lhs < rhs
 *              0 : lhs == rhs
 *              +1: ls > rhs
 *
 * function pointer: void (*deleteUserData)(Heap<T>* pHeap)
 *      remove user's data in case that T is a pointer type
 *      Users should pass &Heap<T>::free for "deleteUserData"
 *
 */
template <class T>
class Heap : public IHeap<T> {
 public:
  class Iterator;  // forward declaration

 protected:
  T* elements;   // a dynamic array to contain user's data
  int capacity;  // size of the dynamic array
  int count;     // current count of elements stored in this heap
  int (*comparator)(T& lhs, T& rhs);       // see above
  void (*deleteUserData)(Heap<T>* pHeap);  // see above

 public:
  Heap(int (*comparator)(T&, T&) = 0, void (*deleteUserData)(Heap<T>*) = 0);

  Heap(const Heap<T>& heap);                // copy constructor
  Heap<T>& operator=(const Heap<T>& heap);  // assignment operator

  ~Heap();
  int size() const;
  // Inherit from IHeap: BEGIN
  void push(T item);
  T pop();
  const T peek();
  void remove(T item, void (*removeItemData)(T) = 0);
  bool contains(T item);
  int size();
  void heapify(T array[], int size);
  void clear();
  bool empty();
  string toString(string (*item2str)(T&) = 0);
  // Inherit from IHeap: END

  void println(string (*item2str)(T&) = 0) {
    cout << toString(item2str) << endl;
  }

  Iterator begin() { return Iterator(this, true); }
  Iterator end() { return Iterator(this, false); }

 public:
  /* if T is pointer type:
   *     pass the address of method "free" to Heap<T>'s constructor:
   *     to:  remove the user's data (if needed)
   * Example:
   *  Heap<Point*> heap(&Heap<Point*>::free);
   *  => Destructor will call free via function pointer "deleteUserData"
   */
  static void free(Heap<T>* pHeap) {
    for (int idx = 0; idx < pHeap->count; idx++) delete pHeap->elements[idx];
  }

 private:
  bool aLTb(T& a, T& b) { return compare(a, b) < 0; }

  int compare(T& a, T& b) {
    if (comparator != 0)
      return comparator(a, b);
    else {
      if (a < b)
        return -1;
      else if (a > b)
        return 1;
      else
        return 0;
    }
  }

  void ensureCapacity(int minCapacity);
  void swap(int a, int b);
  void reheapUp(int position);
  void reheapDown(int position);
  int getItem(T item);

  void removeInternalData();
  void copyFrom(const Heap<T>& heap);

  //////////////////////////////////////////////////////////////////////
  ////////////////////////  INNER CLASSES DEFNITION ////////////////////
  //////////////////////////////////////////////////////////////////////

 public:
  // Iterator: BEGIN
  class Iterator {
   private:
    Heap<T>* heap;
    int cursor;

   public:
    Iterator(Heap<T>* heap = 0, bool begin = 0) {
      this->heap = heap;
      if (begin && (heap != 0)) cursor = 0;
      if (!begin && (heap != 0)) cursor = heap->size();
    }
    Iterator& operator=(const Iterator& iterator) {
      this->heap = iterator.heap;
      this->cursor = iterator.cursor;
      return *this;
    }

    T& operator*() { return this->heap->elements[cursor]; }
    bool operator!=(const Iterator& iterator) {
      return this->cursor != iterator.cursor;
    }
    // Prefix ++ overload
    Iterator& operator++() {
      cursor++;
      return *this;
    }
    // Postfix ++ overload
    Iterator operator++(int) {
      Iterator iterator = *this;
      ++*this;
      return iterator;
    }
    void remove(void (*removeItemData)(T) = 0) {
      this->heap->remove(this->heap->elements[cursor], removeItemData);
    }
  };
  // Iterator: END
};

//////////////////////////////////////////////////////////////////////
////////////////////////     METHOD DEFNITION      ///////////////////
//////////////////////////////////////////////////////////////////////

template <class T>
int Heap<T>::size() const {
  return count;
}

template <class T>
Heap<T>::Heap(int (*comparator)(T&, T&), void (*deleteUserData)(Heap<T>*)) {
  this->capacity = 10;
  this->count = 0;
  this->comparator = comparator;
  //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
  this->deleteUserData = deleteUserData;
  this->elements = new T[capacity];
}

template <class T>
Heap<T>::Heap(const Heap<T>& heap) {
  //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
  copyFrom(heap);
}

template <class T>
Heap<T>& Heap<T>::operator=(const Heap<T>& heap) {
  if (this != &heap) {
    removeInternalData();
    //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
    copyFrom(heap);
  }
  return *this;
}

template <class T>
Heap<T>::~Heap() {
  //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
  removeInternalData();
}

template <class T>
void Heap<T>::push(T item) {
  ensureCapacity(count + 1);
  elements[count] = item;
  reheapUp(count);
  //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
  count++;
}

template <class T>
T Heap<T>::pop() {
  if (count == 0) throw std::underflow_error("Calling to peek with the empty heap.");
  T item = elements[0];
  elements[0] = elements[count - 1];
  count--;
  //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
  reheapDown(0);
  return item;
}


template <class T>
const T Heap<T>::peek() {
  if (count == 0) throw std::underflow_error("Calling to peek with the empty heap.");
  //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
  return elements[0];
}

template <class T>
void Heap<T>::remove(T item, void (*removeItemData)(T)) {
  int pos = getItem(item);
  if (pos == -1) return;
  //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
  if (removeItemData != 0) removeItemData(elements[pos]);
  elements[pos] = elements[count - 1];
  count--;
  //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
  reheapDown(pos);  
}

template <class T>
bool Heap<T>::contains(T item) {
  //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
  return getItem(item) != -1;
}

template <class T>
int Heap<T>::size() {
  //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
  return count;
}

template <class T>
void Heap<T>::heapify(T array[], int size) {
  for (int i = 0; i < size; ++i) {
    //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
    this->push(array[i]);
  }
}

template <class T>
void Heap<T>::clear() {
  this->removeInternalData();
  this->count = 0;
  this->capacity = 10;
  //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
  this->elements = new T[capacity];
}

template <class T>
bool Heap<T>::empty() {
  return count == 0;
  //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
}

template <class T>
string Heap<T>::toString(string (*item2str)(T&)) {
  stringstream os;
  if (item2str != 0) {
    os << "[";
    for (int idx = 0; idx < count - 1; idx++)
      os << item2str(elements[idx]) << ",";
    if (count > 0) os << item2str(elements[count - 1]);
    os << "]";
  } else {
    os << "[";
    for (int idx = 0; idx < count - 1; idx++) os << elements[idx] << ",";
    if (count > 0) os << elements[count - 1];
    os << "]";
  }
  return os.str();
}

//////////////////////////////////////////////////////////////////////
//////////////////////// (private) METHOD DEFNITION //////////////////
//////////////////////////////////////////////////////////////////////

template <class T>
void Heap<T>::ensureCapacity(int minCapacity) {
  if (minCapacity >= capacity) {
    // re-allocate
    int old_capacity = capacity;
    capacity = old_capacity + (old_capacity >> 2);
    try {
      T* new_data = new T[capacity];
      // OLD: memcpy(new_data, elements, capacity*sizeof(T));
      memcpy(new_data, elements, old_capacity * sizeof(T));
      delete[] elements;
      elements = new_data;
    } catch (std::bad_alloc e) {
      e.what();
    }
  }
}

template <class T>
void Heap<T>::swap(int a, int b) {
  T temp = this->elements[a];
  this->elements[a] = this->elements[b];
  this->elements[b] = temp;
}

template <class T>
void Heap<T>::reheapUp(int position) {
  int parent = (position - 1) / 2;
  while (position > 0 && aLTb(elements[position], elements[parent])) {
    swap(position, parent);
    position = parent;
    //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
    parent = (position - 1) / 2;
  }
}

template <class T>
void Heap<T>::reheapDown(int position) {
    int leftChild = 2 * position + 1;
    int rightChild = 2 * position + 2;
    int smallest = position;

    if (leftChild < count && aLTb(elements[leftChild], elements[smallest])) {
        smallest = leftChild;
    }

    if (rightChild < count && aLTb(elements[rightChild], elements[smallest])) {
        smallest = rightChild;
    }
    //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
    if (smallest != position) {
        swap(position, smallest);
        reheapDown(smallest);
    }
}

template <class T>
int Heap<T>::getItem(T item) {
  for (int i = 0; i < count; ++i) {
    if (comparator != nullptr) {
      if (comparator(elements[i], item) == 0)
        return i;
    } else {
      //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
      if (elements[i] == item)
        return i;
    }
  }
  return -1;
}

template <class T>
void Heap<T>::removeInternalData() {
  if (this->deleteUserData != 0)
    deleteUserData(this);  // clear users's data if they want
  delete[] elements;
}

template <class T>
void Heap<T>::copyFrom(const Heap<T>& heap) {
  capacity = heap.capacity;
  count = heap.count;
  elements = new T[capacity];
  this->comparator = heap.comparator;

  this->deleteUserData = nullptr;

  // Copy items from heap:
  for (int idx = 0; idx < heap.size(); idx++) {
    this->elements[idx] = heap.elements[idx];
  }
}

#endif /* HEAP_H */
