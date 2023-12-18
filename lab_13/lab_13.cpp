#include <iostream>
#include <windows.h>
#include <string>
#include "Treap.h"

using namespace std;

template <typename T>
T Input(string message = "Введіть значення: ") {
    T value;
    cout << message; cin >> value;
    return value;
}

int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    Treap treap;

    //Default data
    treap.add({ 5, 14 });
    treap.add({ 2, 11 });
    treap.add({ 0, 6 });
    treap.add({ 3, 8 });
    treap.add({ 4, 1 });
    treap.add({ 13, 12 });
    treap.add({ 7, 9 });
    treap.add({ 19, 10 });
    treap.add({ 15, 7 });
    treap.add({ 14, 2 });
    treap.add({ 18, 3 });
    treap.add({ 17, 0 });
    treap.add({ 20, 5 });

    int answ;
    string result;
    do {
        system("cls");

        treap.print();

        cout << "\n";

        if (result != "") { cout << "###  Результат: " << result; result = ""; }

        cout << "\n";
        cout << "\n**********************";
        cout << "\n#1 -> Додати";
        cout << "\n#2 -> Видалити";
        cout << "\n#3 -> Знайти";
        cout << "\n----------------------";
        cout << "\n#4 -> Очистити";
        cout << "\n**********************";
        cout << "\n\n#0 -> Вихід";

        cout << "\n\nВибір: "; cin >> answ;

        cout << "\n";
        switch (answ) {
        case 1:	//		Додати
            treap.add(Input<Treap::KeyWeight>(""));
            break;
        case 2:	//		Видалити
            result = treap.remove(Input<int>("Введіть ключ: ")) ? "" : "Елемент не знайдено!";
            break;
        case 3:	//		Знайти
            result = treap.search(Input<int>("Введіть ключ: ")) ? "Елемент знайдено!" : "Елемент НЕ знайдено!";
            break;
        case 4:	//		Очистити
            treap.clear();
            break;
        }
    } while (answ != 0);
}