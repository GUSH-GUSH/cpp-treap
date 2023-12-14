#pragma once

#include <iostream>

using namespace std;

template <typename T>
class BinarySearchTree {
private:
	struct node {
		T data;
		node* parent;
		node* r_child;
		node* l_child;

		node(const T data, node* parent, node* r_child = NULL, node* l_child = NULL) {
			this->data = data; this->parent = parent; set_rchild(r_child); set_lchild(l_child);
		}

		void set_rchild(node* r_child) {
			this->r_child = r_child;
			if(r_child) r_child->parent = this;
		}
		void set_lchild(node* l_child) {
			this->l_child = l_child;
			if (l_child) l_child->parent = this;
		}
	};

	node* root = NULL;
public:

	~BinarySearchTree() { clear(); }

	void add(const T data) { _add(data, this->root); }
	void remove(const T& data);
	bool search(const T& data) const { return _search(this->root, data); }

	void clear() { _clear(this->root); root = NULL; }

	void print() const { _print(this->root); }
	
private:
	node* get_node(const T& data) const { return _search(this->root, data); }

	void _add(const T& data, node*& root, node* parent = NULL);
	node* _search(node* const root, const T& data) const;

	void _clear(node* root);

	void _print(const node* const root, const size_t level = 0) const;

	node* _min(node* root) const;
	node* _max(node* root) const;
};

#include "BinarySearchTree.inl"
