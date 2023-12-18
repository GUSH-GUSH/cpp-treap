#pragma once

#include <iostream>

using namespace std;

template <typename TKey, typename TWeight>
struct KeyWeight {
	TKey key;
	TWeight weight;
};

template <typename TKey, typename TWeight>
ostream& operator<<(ostream& out, const KeyWeight<TKey, TWeight>& data)
{
	return out << "(" << data.key << "|" << data.weight << ")";
}

template <typename T>
class Treap {
private:
	struct node {
		KeyWeight <T, int> data;
		node* parent, * rchild, * lchild;

		node(const KeyWeight<T, int> data, node* parent, node* rchild = NULL, node* lchild = NULL)
		{ this->data = data; this->parent = parent; set_rchild(rchild); set_lchild(lchild); }

		void set_rchild(node* rchild) { this->rchild = rchild; if (rchild) rchild->parent = this; }
		void set_lchild(node* lchild) { this->lchild = lchild; if (lchild) lchild->parent = this; }
	};

	node* root = NULL;
public:

	Treap() {}
	~Treap() { clear(); }

	void add(const KeyWeight<T, int>& data);
	bool remove(const T& key);

	/* === From lab_9(binary_tree) === */
	void add__binary_tree(const KeyWeight<T, int> data) { _add__binary_tree(data, this->root); }
	void remove__binary_tree(const T& data);
	bool search(const T& data) const { return _search(this->root, data); }
	void clear() { _clear(this->root); root = NULL; }
	void print(const bool with_parent_link = false) const { _print(this->root, 0, with_parent_link); }
	/* =============================== */
private:

	Treap(node* root) { this->root = root; }

	//pair.first = left, pair.second = right
	static pair<node*, node*> _split(node* treap, const T key);

	static node* _merge(node* left, node* right);


	/* === From lab_9(binary_tree) === */
	node* get_node(const T& data) const { return _search(this->root, data); }
	void _add__binary_tree(const KeyWeight<T, int>& data, node*& root, node* parent = NULL);
	node* _search(node* const root, const T& data) const;

	void _clear(node* root);
	void _print(const node* const root, const size_t level = 0, const bool with_parent_link = false) const;

	node* _min(node* root) const;
	node* _max(node* root) const;
	/* =============================== */

};