#include <iostream>
#include "Treap.h"

using namespace std;

int main()
{
    
    /*Treap<int> treap;
    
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

    //Treap<int> treap2 = treap;

    //treap.clear();

    //treap2.print();

    //cout << "\n\n";
    //treap.print();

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
    
    merged.print();*/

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

    treap.add({22, 4});
    //treap.add({22, 11});
    //treap.add({22, 16});
    cout << "\n\n\n";

    treap.print();

    treap.remove(22);
    
    cout << "\n\n\n";

    treap.print();

    //system("cls");

    pair<int, char> pair1 { 5, 'd' };

    //pair1 = pair<int, char>(3, 'd');
    
    //cout << pair1.first << " | " << pair1.second << endl;

}