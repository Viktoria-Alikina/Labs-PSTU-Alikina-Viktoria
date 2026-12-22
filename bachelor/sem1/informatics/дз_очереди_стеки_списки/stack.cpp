#include <iostream>
using namespace std;
// ОДНОСВЯЗНАЯ СТЕК
struct Node
{
    int data;
    Node* next;
};
struct Stack
{
    Node* top = NULL;
    int size = 0;
};
// Добавление на вершину
void push(Stack& s, int x)
{
    s.top = new Node{x, s.top};
    s.size++;
}
// Извлечение с вершины (стек не пуст)
int pop(Stack& s)
{
    Node* p = s.top;
    int x = p->data;
    s.top = p->next;
    delete p;
    s.size--;
    return x;
}
// ДВУСВЯЗНЫЙ СТЕК
struct DNode
{
    int data;
    DNode* next;
    DNode* prev;
};
struct DStack
{
    DNode* top = NULL;
    int size = 0;
};
// Добавление на вершину
void push(DStack& s, int x)
{
    DNode* p = new DNode{x, s.top, NULL};
    if (s.top != NULL) s.top->prev = p;
    s.top = p;
    s.size++;
}
// Извлечение с вершины (стек не пуст)
int pop(DStack& s)
{
    DNode* p = s.top;
    int x = p->data;
    s.top = p->next;
    if (s.top != NULL) s.top->prev = NULL;
    delete p;
    s.size--;
    return x;
}
// Перекладывание всех элементов из одного стека в другой
template <class S>
void moveAll(S& from, S& to)
{
    while (from.size > 0) push(to, pop(from));
}
// Добавление в начало (на вершину)
template <class S>
void pushFront(S& s, int x)
{
    push(s, x);
}
// Добавление в конец (на дно)
template <class S>
void pushBack(S& s, int x)
{
    S t;
    moveAll(s, t);
    push(s, x);
    moveAll(t, s);
}
// Добавление по индексу
template <class S>
void insertAt(S& s, int k, int x)
{
    if (k < 0) return;
    S t;
    for (int i = 0; i < k && s.size > 0; i++) push(t, pop(s));
    push(s, x);
    moveAll(t, s);
}
// Добавление до элемента
template <class S>
void insertBefore(S& s, int a, int x)
{
    S t;
    while (s.size > 0 && s.top->data != a) push(t, pop(s));
    if (s.size > 0) push(s, x);
    moveAll(t, s);
}
// Добавление после элемента
template <class S>
void insertAfter(S& s, int a, int x)
{
    S t;
    while (s.size > 0 && s.top->data != a) push(t, pop(s));
    if (s.size > 0)
    {
        push(t, pop(s));
        push(s, x);
    }
    moveAll(t, s);
}
// Удаление k элементов, начиная с индекса
template <class S>
void eraseK(S& s, int k, int count)
{
    if (k < 0) return;
    S t;
    for (int i = 0; i < k && s.size > 0; i++) push(t, pop(s));
    for (int i = 0; i < count && s.size > 0; i++) pop(s);
    moveAll(t, s);
}
// Сортировка вставками
template <class S>
void sortStack(S& s, bool asc)
{
    S r;
    while (s.size > 0)
    {
        int x = pop(s);
        while (r.size > 0 && (asc ? r.top->data < x : r.top->data > x)) push(s, pop(r));
        push(r, x);
    }
    s = r;
}
// Вывод стека от вершины ко дну
template <class S>
void print(S& s)
{
    S t;
    while (s.size > 0)
    {
        int v = pop(s);
        cout << v << " ";
        push(t, v);
    }
    moveAll(t, s);
    cout << endl;
}
// Удаление стека
template <class S>
void clear(S& s)
{
    while (s.size > 0) pop(s);
}
// ГЛАВНАЯ ФУНКЦИЯ
int main() 
{
    Stack s;
    DStack d;
    int n, x, k, count, a;
    cout << "The number of elements: ";
    cin >> n;

    cout << "elements: ";
    for (int i = 0; i < n; i++) 
    {
        cin >> x;
        pushBack(s, x);
        pushBack(d, x);
    }

    cout << "\nInitial stacks:\n";
    print(s);
    print(d);

    cout << "\nAdding to the beginning: ";
    cin >> x;
    pushFront(s, x);
    pushFront(d, x);
    print(s);
    print(d);

    cout << "Adding to the end: ";
    cin >> x;
    pushBack(s, x);
    pushBack(d, x);
    print(s);
    print(d);

    cout << "Index and number for insertion: ";
    cin >> k >> x;
    insertAt(s, k, x);
    insertAt(d, k, x);
    print(s);
    print(d);

    cout << "The number, before which to insert, and the new number: ";
    cin >> a >> x;
    insertBefore(s, a, x);
    insertBefore(d, a, x);
    print(s);
    print(d);

    cout << "The number, after which to insert, and the new number: ";
    cin >> a >> x;
    insertAfter(s, a, x);
    insertAfter(d, a, x);
    print(s);
    print(d);

    cout << "Index and the number of elements to be deleted: ";
    cin >> k >> count;
    eraseK(s, k, count);
    eraseK(d, k, count);
    print(s);
    print(d);

    cout << "Index and the number of elements to be added: ";
    cin >> k >> count;
    cout << "The elements: ";
    for (int i = 0; i < count; i++) 
    {
        cin >> x;
        insertAt(s, k + i, x);
        insertAt(d, k + i, x);
    }
    print(s);
    print(d);

    cout << "\nSorting in ascending order:\n";
    sortStack(s, true);
    sortStack(d, true);
    print(s);
    print(d);

    cout << "Sorting in descending order:\n";
    sortStack(s, false);
    sortStack(d, false);
    print(s);
    print(d);

    cout << "Deleting the stacks:\n";
    clear(s);
    clear(d);
    print(s);
    print(d);
    cout << "The stacks are deleted" << endl;

    return 0;
}
