#include "Treap.h"

template Treap<int>;

template <typename T>
void Treap<T>::add(const KeyWeight<T, int>& data) {
	auto result = _split(root, data.key);
	node* new_node = new node(data, NULL);
	node* right = result.second;
	node* left = _merge(result.first, new_node);
	root = _merge(left, right);
}

template <typename T>
bool Treap<T>::remove(const T& key) {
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

template <typename T>
pair<typename Treap<T>::node*, typename Treap<T>::node*> Treap<T>::_split(node* treap, const T key) {
	if (!treap) return { NULL, NULL };
	else if (treap->data.key < key) {
		auto result = _split(treap->rchild, key);
		treap->set_rchild(result.first);
		treap->parent = NULL;
		if (result.second) result.second->parent = NULL;
		return { treap, result.second };
	}
	else {
		auto result = _split(treap->lchild, key);
		treap->set_lchild(result.second);
		treap->parent = NULL;
		if (result.first) result.first->parent = NULL;
		return { result.first, treap };
	}
}

template <typename T>
typename Treap<T>::node* Treap<T>::_merge(node* left, node* right) {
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


template <typename T>
typename Treap<T>::node* Treap<T>::_copy(const node* other) {
	if (!other) return NULL;
	node* new_node = new node(other->data, NULL);
	new_node->set_lchild(_copy(other->lchild));
	new_node->set_rchild(_copy(other->rchild));
	return new_node;
}

/* === From lab_9(binary_tree) === */
template <typename T>
typename Treap<T>::node* Treap<T>::_search(node* const root, const T& data) const {
	if (!root) return NULL;
	if (data < root->data.key) return _search(root->lchild, data);
	if (data > root->data.key) return _search(root->rchild, data);
	return root;
}
template <typename T> void Treap<T>::remove__binary_tree(const T& data) {
	node* remove = get_node(data);
	if (!remove) throw exception("Елемент не знайдено!");

	node* parent = remove->parent;
	node*& prnt_link = (remove == this->root) ? this->root :
		(parent->lchild == remove) ? parent->lchild : parent->rchild;

	if (!remove->lchild && !remove->rchild) prnt_link = NULL;
	else if (!remove->lchild) prnt_link = remove->rchild;
	else if (!remove->rchild) prnt_link = remove->lchild;
	else {
		node* min_right = _min(remove->rchild);

		min_right->set_lchild(remove->lchild);
		prnt_link = min_right;

		if (min_right != remove->rchild) {
			min_right->parent->set_lchild(min_right->rchild);
			min_right->set_rchild(remove->rchild);
		}
	}
	if (prnt_link) prnt_link->parent = parent;
	delete remove;
}
template <typename T> void Treap<T>::_add__binary_tree(const KeyWeight<T, int>& data, node*& root, node* parent) {
	if (!root) { root = new node(data, parent); return; }
	if (data.key < root->data.key) _add__binary_tree(data, root->lchild, root);
	else if (data.key > root->data.key) _add__binary_tree(data, root->rchild, root);
	else throw exception("Елемент вже існує!");
}
template <typename T> void Treap<T>::_clear(node* root) {
	if (!root) return;
	_clear(root->lchild);
	_clear(root->rchild);
	delete root;
}
template <typename T> void Treap<T>::_print(const node* const root, const size_t level, const bool with_parent_link) const {
	if (!root) { cout << "null\n"; return; }
	
	if(with_parent_link) cout << root->data << "  -->  parent " << (root->parent ? root->parent->data : KeyWeight<T, int>{0,0}) << "\n";
	else cout << root->data << "\n";
	if (!root->lchild && !root->rchild) return;
	for (size_t i = 0; i <= level; i++) cout << " |    ";
	cout << "(R) -> "; _print(root->rchild, level + 1);
	for (size_t i = 0; i <= level; i++) cout << " |    ";
	cout << "(L) -> "; _print(root->lchild, level + 1);
}
template <typename T>
typename Treap<T>::node* Treap<T>::_min(node* root) const {
	if (!root) return NULL;
	node* min = _min(root->lchild);
	if (!min) return root;
	return min;
}
template <typename T>
typename Treap<T>::node* Treap<T>::_max(node* root) const {
	if (!root) return NULL;
	node* max = _max(root->rchild);
	if (!max) return root;
	return max;
}
/* =============================== */
