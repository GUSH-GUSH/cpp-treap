#pragma once

#include <iostream>

using namespace std;

template <typename TKey, typename TWeight>
struct KeyWeight{
	TKey key;
	TWeight weight;
};

template <typename TKey, typename TWeight>
ostream& operator<<(ostream& out, const KeyWeight<TKey, TWeight>& data)
{ return out << "(" << data.key << "|" << data.weight << ")"; }

template <typename T>
class Treap {
private:
	struct node {
		KeyWeight <T, int> data;
		node* parent;
		node* rchild;
		node* lchild;

		node(const KeyWeight<T, int> data, node* parent, node* rchild = NULL, node* lchild = NULL);

		void set_rchild(node* rchild);
		void set_lchild(node* lchild);
	};

	node* root = NULL;
public:

	~Treap() { clear(); }

	void add__binary_tree(const KeyWeight<T, int> data) { _add__binary_tree(data, this->root); }
	void remove(const T& data);
	bool search(const T& data) const { return _search(this->root, data); }

	void clear() { _clear(this->root); root = NULL; }

	void print() const { _print(this->root); }

private:
	node* get_node(const T& data) const { return _search(this->root, data); }

	void _add__binary_tree(const KeyWeight<T, int>& data, node*& root, node* parent = NULL);
	node* _search(node* const root, const T& data) const;

	void _clear(node* root);

	void _print(const node* const root, const size_t level = 0) const;

	node* _min(node* root) const;
	node* _max(node* root) const;
};

template <typename T>
Treap<T>::node::node(const KeyWeight<T, int> data, node* parent, node* rchild, node* lchild) {
	this->data = data;
	this->parent = parent;
	set_rchild(rchild);
	set_lchild(lchild);
}
template <typename T>
void Treap<T>::node::set_rchild(node* rchild) {
	this->rchild = rchild;
	if (rchild) rchild->parent = this;
}
template <typename T>
void Treap<T>::node::set_lchild(node* lchild) {
	this->lchild = lchild;
	if (lchild) lchild->parent = this;
}