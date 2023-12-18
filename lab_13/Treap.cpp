#include "Treap.h"


void Treap::add(const KeyWeight& data) {
	auto result = _split(root, data.key);
	node* new_node = new node(data, NULL);
	node* right = result.second;
	node* left = _merge(result.first, new_node);
	root = _merge(left, right);
}

bool Treap::remove(const int& key) {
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


pair<Treap::node*, Treap::node*> Treap::_split(node* treap, const int key) {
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

Treap::node* Treap::_merge(node* left, node* right) {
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


ostream& operator<<(ostream& out, const Treap::KeyWeight& data)
{
	return out << "(" << data.key << " <=> " << data.weight << ")";
}

istream& operator>>(istream& in, Treap::KeyWeight& data)
{
	cout << "¬вед≥ть ключ: "; in >> data.key;
	cout << "¬вед≥ть пр≥ор≥тет: "; in >> data.weight;
	return in;
}


Treap::node* Treap::_search(node* const root, const int& data) const {
	if (!root) return NULL;
	if (data < root->data.key) return _search(root->lchild, data);
	if (data > root->data.key) return _search(root->rchild, data);
	return root;
}
void Treap::_clear(node* root) {
	if (!root) return;
	_clear(root->lchild);
	_clear(root->rchild);
	delete root;
}
void Treap::_print(const node* const root, const size_t level, const bool with_parent_link) const {
	if (!root) { cout << "null\n"; return; }

	if (with_parent_link) cout << root->data << "  -->  parent " << (root->parent ? root->parent->data : KeyWeight{ 0,0 }) << "\n";
	else cout << root->data << "\n";

	if (!root->lchild && !root->rchild) return;
	
	for (size_t i = 0; i <= level; i++) cout << "|    ";
	cout << "R->"; _print(root->rchild, level + 1);
	for (size_t i = 0; i <= level; i++) cout << "|    ";
	cout << "L->"; _print(root->lchild, level + 1);
}
