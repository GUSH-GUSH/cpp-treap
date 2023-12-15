#include <iostream>
#include "Treap.h"

using namespace std;

int main()
{
    Treap<int> treap;

    treap.add__binary_tree({20, 100});
    treap.add__binary_tree({10, 84});
    treap.add__binary_tree({95, 90});
    treap.add__binary_tree({5, 75});
    treap.add__binary_tree({15, 80});
    treap.add__binary_tree({50, 80});
    treap.add__binary_tree({99, 85});
    treap.add__binary_tree({25, 55});
    treap.add__binary_tree({70, 64});
    treap.add__binary_tree({22, 45});
    treap.add__binary_tree({44, 35});
    treap.add__binary_tree({65, 25});
    treap.add__binary_tree({80, 30});

  /*  Treap<int> treap2 = treap;

    treap.clear();

    treap2.print();

    cout << "\n\n";
    treap.print();*/

    Treap<int>* left;
    Treap<int>* right;

    auto result = treap.split(25);

    cout << "LEFT\n";
    result.L->print();
    
    cout << "\n\n\n";

    cout << "RIGHT\n";
    result.R->print();

    cout << "\n\n\n\n\n";
    
    cout << "MERGED\n";
    Treap<int> merged = Treap<int>::merge(*result.L, *result.R);
    
    merged.print();
}