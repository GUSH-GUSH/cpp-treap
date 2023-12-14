#pragma once

#ifndef BINARY_SEARCH_TREE_INL
#define BINARY_SEARCH_TREE_INL

#include "BinarySearchTree.h"

template <typename T> void BinarySearchTree<T>::remove(const T& data) {
	node* remove = get_node(data);
	if (!remove) throw exception("Елемент не знайдено!");

	node* parent = remove->parent;
	node*& prnt_link = (remove == this->root) ? this->root :
		(parent->l_child == remove) ? parent->l_child : parent->r_child;

	if (!remove->l_child && !remove->r_child) prnt_link = NULL;
	else if (!remove->l_child) prnt_link = remove->r_child;
	else if (!remove->r_child) prnt_link = remove->l_child;
	else {
		node* min_right = _min(remove->r_child);

		min_right->set_lchild(remove->l_child);
		prnt_link = min_right;

		if (min_right != remove->r_child) {
			min_right->parent->set_lchild(min_right->r_child);
			min_right->set_rchild(remove->r_child);
		}
	}
	if (prnt_link) prnt_link->parent = parent;
	delete remove;
}


template <typename T> void BinarySearchTree<T>::_add(const T& data, node*& root, node* parent) {
	if (!root) { root = new node(data, parent); return; }
	if (data < root->data) _add(data, root->l_child, root);
	else if (data > root->data) _add(data, root->r_child, root);
	else throw exception("Елемент вже існує!");
}

template <typename T> typename
BinarySearchTree<T>::node* BinarySearchTree<T>::_search (node* const root, const T& data) const {
	if (!root) return NULL;
	if (data < root->data) return _search(root->l_child, data);
	if (data > root->data) return _search(root->r_child, data);
	return root;
}



template <typename T> void BinarySearchTree<T>::_clear(node* root) {
	if (!root) return;
	_clear(root->l_child);
	_clear(root->r_child);
	delete root;
}


template <typename T> typename
BinarySearchTree<T>::node* BinarySearchTree<T>::_min(node* root) const {
	if (!root) return NULL;
	node* min = _min(root->l_child);
	if (!min) return root;
	return min;
}
template <typename T> typename
BinarySearchTree<T>::node* BinarySearchTree<T>::_max(node* root) const {
	if (!root) return NULL;
	node* max = _max(root->r_child);
	if (!max) return root;
	return max;
}


template <typename T> void BinarySearchTree<T>::_print(const node* const root, const size_t level) const {
	if (!root) { cout << "null\n"; return; }
	cout << "node " << root->data << "\n\n";
	for (size_t i = 0; i <= level; i++) cout << "      ";
	cout << "(L) -> "; _print(root->l_child, level + 1);
	for (size_t i = 0; i <= level; i++) cout << "      ";
	cout << "(R) -> "; _print(root->r_child, level + 1); cout << "\n";
}


#endif //!BINARY_SEARCH_TREE_INL