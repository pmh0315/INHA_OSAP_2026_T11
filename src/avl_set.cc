// MIT License

// Copyright (c) 2026

// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:

// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.

// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
// Author: 채은재
// Date: 2026-11-06

#include "include/avl_set.h"

#include "include/node.h"

int AVLSet::Find(int key) const {
  Node* node = tree_.FindNode(key);
  if (node == nullptr) {
    return -1;
  }
  return tree_.GetDepth(node);
}

int AVLSet::Insert(int key) {
  Node* node = tree_.InsertNode(key);
  if (node == nullptr) {
    return -1;
  }
  return tree_.GetDepth(node);
}

bool AVLSet::Empty() const { return tree_.Empty(); }

int AVLSet::Size() const { return tree_.Size(); }

int AVLSet::Minimum(int key, int* depth) const {
  Node* node = tree_.FindNode(key);
  if (node == nullptr) {
    return -1;
  }

  Node* min_node = tree_.GetMinimum(node);
  *depth = tree_.GetDepth(min_node);
  return min_node->get_key();
}

int AVLSet::Maximum(int key, int* depth) const {
  Node* node = tree_.FindNode(key);
  if (node == nullptr) {
    return -1;
  }

  Node* max_node = tree_.GetMaximum(node);
  *depth = tree_.GetDepth(max_node);
  return max_node->get_key();
}

int AVLSet::Rank(int key, int* depth) const {
  Node* node = tree_.FindNode(key);
  if (node == nullptr) {
    return -1;
  }

  *depth = tree_.GetDepth(node);
  return tree_.GetRank(node);
}

int AVLSet::Erase(int key) {
  Node* node = tree_.FindNode(key);
  if (node == nullptr) {
    return -1;
  }
  int depth = tree_.GetDepth(node);
  tree_.RemoveNode(node);
  return depth;
}
