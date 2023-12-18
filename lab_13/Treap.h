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
{ return out << "(" << data.key << "|" << data.weight << ")"; }

template <typename T>
class Treap {
private:
	struct node {
		KeyWeight <T, int> data;
		node* parent, * rchild, * lchild;

		node(const KeyWeight<T, int> data, node* parent, node* rchild = NULL, node* lchild = NULL);

		void set_rchild(node* rchild);
		void set_lchild(node* lchild);
	};

	node* root = NULL;
public:

	Treap() {}
	Treap(const Treap<T>& other) { this->root = Treap<T>::_copy(other.root); }

	~Treap() { clear(); }

	/* === From lab_9(binary_tree) === */
	void add__binary_tree(const KeyWeight<T, int> data) { _add__binary_tree(data, this->root); }
	void remove__binary_tree(const T& data);
	bool search(const T& data) const { return _search(this->root, data); }
	void clear() { _clear(this->root); root = NULL; }
	void print(const bool with_parent_link = false) const { _print(this->root, 0, with_parent_link); }
	/* =============================== */

	void add(const KeyWeight<T, int>& data);
	bool remove(const T& key);

	Treap<T>& operator=(const Treap<T>& other) {
		if (this == &other) return *this;
		clear();
		this->root = Treap<T>::_copy(other.root);
		return *this;
	}


	//Добавить проверку на макс/мин елементы деревьев (а может и не надо)
	static Treap<T> merge(const Treap<T>& left, const Treap<T>& right) {
		//if (left._max()->data.key > right._min()->data.key) throw exception("Елементи лівого дерева не мають перевищувати елементи правого!");
		node* left_copy = _copy(left.root);
		node* right_copy = _copy(right.root);
		return Treap<T>(_merge(left_copy, right_copy));
	}
	//pair.first = left, pair.second = right
	static pair<Treap<T>*, Treap<T>*> split(const Treap<T>& treap, const T key) {
		auto result = treap.split(key);
		return { result.first, result.second };
	}
	//pair.first = left, pair.second = right
	pair<Treap<T>*, Treap<T>*> split(const T key) const {
		node* copy = Treap<T>::_copy(root);
		auto result = _split(copy, key);
		return { new Treap<T>(result.first), new Treap<T>(result.second) };
	}
private:

	Treap(node* root) { this->root = root; }

	//pair.first = left, pair.second = right
	static pair<node*, node*> _split(node* treap, const T key);

	static node* _merge(node* left, node* right);


	static node* _copy(const node* other);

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