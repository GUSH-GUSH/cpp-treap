#include <iostream>
#include "Treap.h"

using namespace std;

int main()
{
    Treap<int> treap;

    treap.add__binary_tree({ 5, 14 });
    treap.add__binary_tree({ 2, 11 });
    treap.add__binary_tree({ 0, 6 });
    treap.add__binary_tree({ 3, 8 });
    treap.add__binary_tree({ 4, 1 });
    treap.add__binary_tree({ 13, 12 });
    treap.add__binary_tree({ 7, 9 });
    treap.add__binary_tree({ 19, 10 });
    treap.add__binary_tree({ 15, 7 });
    treap.add__binary_tree({ 14, 2 });
    treap.add__binary_tree({ 18, 3 });
    treap.add__binary_tree({ 17, 0 });
    treap.add__binary_tree({ 20, 5 });

    treap.print();
}