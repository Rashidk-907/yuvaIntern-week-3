#pragma once

#include <cstddef>

template <typename T> class DoubleLinkedList {
public:
  DoubleLinkedList() = default;
  DoubleLinkedList(const DoubleLinkedList &other) = delete;
  DoubleLinkedList &operator=(const DoubleLinkedList &other) = delete;
  DoubleLinkedList(DoubleLinkedList &&obj) noexcept;
  DoubleLinkedList &operator=(DoubleLinkedList &&other);

  void print();
  void print_reverse();
  void push_front(const T &val);
  bool contains(const T &val);
  void push_back(const T &val);
  bool remove(const T &val);
  void sort();
  ~DoubleLinkedList();

private:
  struct Node {
    T data;
    Node *next;
    Node *prev;

    Node(T data, Node *next = nullptr, Node *prev = nullptr)
        : data(data), next(next), prev(prev) {}
  };

  Node *head{};
  Node *tail{};
  std::size_t size{};

  void clear();
};
