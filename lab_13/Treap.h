#pragma once

#include <iostream>

using namespace std;

class Treap {
public:
	struct KeyWeight { int key; int weight; };
private:
	struct node {
		KeyWeight data;
		node* parent, * rchild, * lchild;

		node(const KeyWeight data, node* parent, node* rchild = NULL, node* lchild = NULL)
		{
			this->data = data; this->parent = parent; set_rchild(rchild); set_lchild(lchild);
		}

		void set_rchild(node* rchild) { this->rchild = rchild; if (rchild) rchild->parent = this; }
		void set_lchild(node* lchild) { this->lchild = lchild; if (lchild) lchild->parent = this; }
	};

	node* root = NULL;
public:
	Treap() {}
	~Treap() { clear(); }

	void add(const KeyWeight& data);
	bool remove(const int& key);

	bool search(const int& data) const { return search(this->root, data); }
	void clear() { clear(this->root); root = NULL; }
	void print(const bool with_parent_link = false) const { cout << "root\nv\n"; print(this->root, 0, with_parent_link); }
	friend istream& operator>>(istream& in, Treap::KeyWeight& data);
private:

	//pair.first = left, pair.second = right
	static pair<node*, node*> split(node* treap, const int key);
	static node* merge(node* left, node* right);

	node* get_node(const int& data) const { return search(this->root, data); }
	node* search(node* const root, const int& data) const;
	void clear(node* root);
	void print(const node* const root, const size_t level = 0, const bool with_parent_link = false) const;
};
