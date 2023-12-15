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

	static Treap<T>* copy(const Treap<T>& other) { return new Treap<T>(other); }


	//ƒобавить проверку на макс/мин елементы деревьев
	static Treap<T> merge(const Treap<T>& left, const Treap<T>& right) {
		node* left_copy = _copy(left.root);
		node* right_copy = _copy(right.root);
		return Treap<T>(_merge(left_copy, right_copy));
	}

	struct { Treap<T>* L; Treap<T>* R; } split(const T key) {
		node* copy = Treap<T>::_copy(root);
		auto result = _split(copy, key);
		return { new Treap<T>(result.L), new Treap<T>(result.R) };
	}


	void add(const KeyWeight<T, int>& data) {
		auto result = _split(root, data.key);
		node* new_node = new node(data, NULL);
		node* right = result.R;
		node* left = _merge(result.L, new_node);
		root = _merge(left, right);
	}

	bool remove(const T& key) {
		node* removed = get_node(key);
		if (!removed) return false;
		node* parent = removed->parent;
		node* replacement = _merge(removed->lchild, removed->rchild);
		if (replacement) replacement->parent = NULL;
		if (!parent) root = replacement;
		else if (parent->lchild == removed) parent->set_lchild(replacement);
		else parent->set_rchild(replacement);
		delete removed;
		return true;
	}





	Treap<T>& operator=(const Treap<T>& other) {
		if (this == &other) return *this;
		clear();
		this->root = Treap<T>::_copy(other.root);
		return *this;
	}

private:

	Treap(node* root) { this->root = root; }

	static struct { node* L; node* R; } _split(node* treap, const T key) {
		if (!treap) return { NULL, NULL };
		else if (treap->data.key < key) {
			auto result = _split(treap->rchild, key);
			treap->set_rchild(result.L);
			treap->parent = NULL;
			if(result.R) result.R->parent = NULL;
			return { treap, result.R };
		}
		else {
			auto result = _split(treap->lchild, key);
			treap->set_lchild(result.R);
			treap->parent = NULL;
			if(result.L) result.L->parent = NULL;
			return { result.L, treap };
		}
	}

	static node* _merge(node* left, node* right) {
		if (!right) return left;
		if (!left) return right;
		if (left->data.weight > right->data.weight) {
			left->set_rchild(_merge(left->rchild, right));
			return left;
		}
		else {
			right->set_lchild(_merge(left, right->lchild));
			return right;
		}
	}
	
	static node* _copy(const node* other) {
		if (!other) return NULL;
		node* new_node = new node(other->data, NULL);
		new_node->set_lchild(_copy(other->lchild));
		new_node->set_rchild(_copy(other->rchild));
		return new_node;
	}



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