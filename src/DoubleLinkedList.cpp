#include "DoubleLinkedList.hpp"

#include <iostream>

using std::cout;

template <typename T>
DoubleLinkedList<T>::DoubleLinkedList(DoubleLinkedList &&obj) noexcept
    : head(obj.head), tail(obj.tail), size(obj.size)
{
  obj.head = obj.tail = nullptr;
  obj.size = 0;
}

template <typename T>
DoubleLinkedList<T> &DoubleLinkedList<T>::operator=(DoubleLinkedList &&other)
{
  if (this != &other)
  {
    clear();
    head = other.head;
    tail = other.tail;
    size = other.size;
    other.head = other.tail = nullptr;
    other.size = 0;
  }
  return *this;
}

template <typename T>
void DoubleLinkedList<T>::print()
{
  if (!head)
    return;
  auto temp = head;
  while (temp)
  {
    cout << temp->data << "->";
    temp = temp->next;
  }
  cout << "\n";
}

template <typename T>
void DoubleLinkedList<T>::print_reverse()
{
  if (!head)
    return;

  auto temp = tail;
  while (temp)
  {
    cout << "<-" << temp->data;
    temp = temp->prev;
  }
  cout << "\n";
}

template <typename T>
void DoubleLinkedList<T>::sort() {};

template <typename T>
void DoubleLinkedList<T>::push_front(const T &val)
{
  if (!head)
  {
    head = new Node(val);
    tail = head;
  }
  else
  {
    auto temp = new Node(val);
    temp->next = head;
    head->prev = temp;
    head = temp;
  }
  size++;
}

template <typename T>
bool DoubleLinkedList<T>::contains(const T &val)
{
  auto temp = head;
  while (temp)
  {
    if (temp->data == val)
      return true;
    temp = temp->next;
  }
  return false;
}

template <typename T>
void DoubleLinkedList<T>::push_back(const T &val)
{
  if (!head)
  {
    head = new Node{val};
    tail = head;
  }
  else
  {
    auto temp = new Node{val};
    tail->next = temp;
    temp->prev = tail;
    tail = temp;
  }
  size++;
}

template <typename T>
bool DoubleLinkedList<T>::remove(const T &val)
{
  if (!head)
    return false;

  bool removed{false};
  if (head->data == val)
  {
    auto t = head;
    head = head->next;
    if (head)
      head->prev = nullptr;
    else
      tail = nullptr;

    delete t;
    removed = true;
  }
  else if (tail->data == val)
  {
    auto t = tail;
    tail = tail->prev;
    tail->next = nullptr;
    delete t;
    removed = true;
  }
  else
  {
    Node *temp{head}, *prev{nullptr};
    for (int i{}; i < size && temp; i++)
    {
      if (temp->data == val)
      {
        prev->next = temp->next;
        temp->next->prev = temp->prev;
        delete temp;
        removed = true;
        break;
      }
      prev = temp;
      temp = temp->next;
    }
  }
  if (removed)
    size--;
  return removed;
}

template <typename T>
DoubleLinkedList<T>::~DoubleLinkedList() { clear(); }

template <typename T>
void DoubleLinkedList<T>::clear()
{
  while (head)
  {
    auto next = head->next;
    delete head;
    head = next;
  }
  tail = nullptr;
  size = 0;
}
