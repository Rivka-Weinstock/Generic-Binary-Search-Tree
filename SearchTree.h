
#pragma once
#include "Tree.h"

template <class T>
class SearchTree : public Tree<T> {
public:
	void add(T value);
	bool search(T value);
	int level(T val);
	void remove(T val);

private:
	void add(typename Tree<T>::Node* current, T val);
	bool search(typename Tree<T>::Node* current, T val);
	typename Tree<T>::Node* removeRec(typename Tree<T>::Node* current, T val);
	typename Tree<T>::Node* findMin(typename Tree<T>::Node* node);
};

template <class T>
void SearchTree<T>::add(T val) {
	if (!Tree<T>::root) {
		Tree<T>::root = new typename Tree<T>::Node(val);
		return;
	}
	add(Tree<T>::root, val);
}

template <class T>
void SearchTree<T>::add(typename Tree<T>::Node* current, T val) {
	if (current->value <= val) {
		if (!current->right)
			current->right = new typename Tree<T>::Node(val);
		else
			add(current->right, val);
	}
	else {
		if (!current->left)
			current->left = new typename Tree<T>::Node(val);
		else
			add(current->left, val);
	}
}

template <class T>
bool SearchTree<T>::search(T val) {
	return search(Tree<T>::root, val);
}

template <class T>
bool SearchTree<T>::search(typename Tree<T>::Node* current, T val) {
	if (!current)
		return false;
	if (current->value == val)
		return true;
	if (current->value < val)
		return search(current->right, val);
	else
		return search(current->left, val);
}

template<class T>
int SearchTree<T>::level(T val) {
	int counter = 0;
	typename Tree<T>::Node* current = Tree<T>::root;
	while (current) {
		if (current->value == val)
			return counter;
		counter++;
		if (val < current->value)
			current = current->left;
		else
			current = current->right;
	}
	return -1; 
}

template<class T>
void SearchTree<T>::remove(T val) {
	Tree<T>::root = removeRec(Tree<T>::root, val);
}

template<class T>
typename Tree<T>::Node* SearchTree<T>::removeRec(typename Tree<T>::Node* current, T val) {
	if (!current)
		return nullptr;

	if (val < current->value)
		current->left = removeRec(current->left, val);
	else if (val > current->value)
		current->right = removeRec(current->right, val);
	else {
		// ????? ?? ????? ????? ?????
		if (!current->left && !current->right) {
			delete current;
			return nullptr;
		}
		else if (!current->left) {
			typename Tree<T>::Node* temp = current->right;
			delete current;
			return temp;
		}
		else if (!current->right) {
			typename Tree<T>::Node* temp = current->left;
			delete current;
			return temp;
		}
		else {
			typename Tree<T>::Node* minNode = findMin(current->right);
			current->value = minNode->value;
			current->right = removeRec(current->right, minNode->value);
		}
	}
	return current;
}

template<class T>
typename Tree<T>::Node* SearchTree<T>::findMin(typename Tree<T>::Node* node) {
	while (node && node->left)
		node = node->left;
	return node;
}
