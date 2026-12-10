#include <iostream>
using namespace std;
// ОДНОСВЯЗНЫЙ СПИСОК
struct Node 
{
    int data;
    Node* next;
};
// Добавление в начало
void pushFront(Node*& h, int x) 
{
    h = new Node{x, h};
}
// Добавление в конец
void pushBack(Node*& h, int x) 
{
    Node* p = new Node{x, NULL};
    if (h == NULL) 
    {
        h = p;
        return;
    }
    Node* t = h;
    while (t->next != NULL)
    {
        t = t->next;
    }
    t->next = p;
}
// Добавление по индексу
void insertAt(Node*& h, int k, int x) 
{
    if (k < 0) return;
    if (k == 0) 
    {
        pushFront(h, x);
        return;
    }
    Node* t = h;
    for (int i = 0; t != NULL && i < k - 1; i++)
    {
        t = t->next;
    }
    if (t == NULL) 
    {
        pushBack(h, x);
        return;
    }
    t->next = new Node{x, t->next};
}
// Добавление до элемента
void insertBefore(Node*& h, int a, int x) 
{
    if (h == NULL) return;
    if (h->data == a) 
    {
        pushFront(h, x);
        return;
    }
    Node* t = h;
    while (t->next != NULL && t->next->data != a)
    {
        t = t->next;
    }
    if (t->next != NULL)
    {
        t->next = new Node{x, t->next};
    }
}
// Добавление после элемента
void insertAfter(Node* h, int a, int x) 
{
    while (h != NULL && h->data != a)
    {
        h = h->next;
    }
    if (h != NULL) 
    {
        Node* p = new Node{x, h->next};
        h->next = p;
    }
}
// Удаление элементов по индексу
void eraseAt(Node*& h, int k) 
{
    if (h == NULL || k < 0) return;
    if (k == 0) 
    {
        Node* t = h;
        h = h->next;
        delete t;
        return;
    }
    Node* t = h;
    for (int i = 0; t->next != NULL && i < k - 1; i++)
    {
        t = t->next;
    }
    if (t->next == NULL) return;
    Node* p = t->next;
    t->next = p->next;
    delete p;
}
// Удаление к элементов, начиная с заданного индекса
void eraseK(Node*& h, int k, int count) 
{
    for (int i = 0; i < count; i++)
    {
        eraseAt(h, k);
    }
}
// Сортировка вставками
void sortList(Node*& h, bool asc) 
{
    Node* s = NULL;
    while (h != NULL) 
    {
        Node* t = h;
        h = h->next;
        if (s == NULL || (asc ? t->data < s->data : t->data > s->data)) 
        {
            t->next = s;
            s = t;
        } 
        else 
        {
            Node* p = s;
            while (p->next != NULL && (asc ? p->next->data <= t->data : p->next->data >= t->data))
            {
                p = p->next;
            }
            t->next = p->next;
            p->next = t;
        }
    }
    h = s;
}
// Удвоение списка
void doubleList(Node* h) 
{
    while (h != NULL) 
    {
        Node* p = new Node{h->data, h->next};
        h->next = p;
        h = p->next;
    }
}
// Вывод списка
void printList(Node* h) 
{
    while (h != NULL) 
    {
        cout << h->data << " ";
        h = h->next;
    }
    cout << endl;
}
// Очистка списка
void clearList(Node*& h) 
{
    while (h != NULL) 
    {
        Node* t = h;
        h = h->next;
        delete t;
    }
}
// ДВУСВЯЗНЫЙ СПИСОК
struct DNode 
{
    int data;
    DNode* next;
    DNode* prev;
};
// Добавление в начало
void dPushFront(DNode*& h, DNode*& tail, int x) 
{
    DNode* p = new DNode{x, h, NULL};
    if (h != NULL) 
    {
        h->prev = p;
    }
    else 
    {
        tail = p;
    }
    h = p;
}
// Добавление в конец
void dPushBack(DNode*& h, DNode*& tail, int x) 
{
    DNode* p = new DNode{x, NULL, tail};
    if (tail != NULL) 
    {
        tail->next = p;
    }
    else 
    {
        h = p;
    }
    tail = p;
}
// Поиск по индексу
DNode* findAt(DNode* h, int k) 
{
    if (k < 0) 
    {
        return NULL;
    }
    for (int i = 0; h != NULL && i < k; i++)
    {
        h = h->next;
    }
    return h;
}
// Добавление по индексу
void dInsertAt(DNode*& h, DNode*& tail, int k, int x) 
{
    if (k < 0) return;
    if (k == 0) 
    {
        dPushFront(h, tail, x);
        return;
    }
    DNode* t = findAt(h, k);
    if (t == NULL) 
    {
        dPushBack(h, tail, x);
        return;
    }
    DNode* p = new DNode{x, t, t->prev};
    t->prev->next = p;
    t->prev = p;
}
// Добавление до элемента
void dInsertBefore(DNode*& h, DNode*& tail, int a, int x) 
{
    DNode* t = h;
    while (t != NULL && t->data != a) 
    {
        t = t->next;
    }
    if (t == NULL) return;
    if (t == h) 
    {
        dPushFront(h, tail, x);
        return;
    }
    DNode* p = new DNode{x, t, t->prev};
    t->prev->next = p;
    t->prev = p;
}
// Добавленик после элемента
void dInsertAfter(DNode*& h, DNode*& tail, int a, int x) 
{
    DNode* t = h;
    while (t != NULL && t->data != a) 
    {
        t = t->next;
    }
    if (t == NULL) return;
    DNode* p = new DNode{x, t->next, t};
    if (t->next != NULL) 
    {
        t->next->prev = p;
    }
    else 
    {
        tail = p;
    }
    t->next = p;
}
// Удаление элемента по индексу
void dEraseAt(DNode*& h, DNode*& tail, int k) 
{
    DNode* t = findAt(h, k);
    if (t == NULL) return;
    if (t->prev != NULL) 
    {
        t->prev->next = t->next;
    }
    else 
    {
        h = t->next;
    }
    if (t->next != NULL) 
    {
        t->next->prev = t->prev;
    }
    else 
    {
        tail = t->prev;
    }
    delete t;
}
// Удаление к элементов, начиная с указанного индекса
void dEraseK(DNode*& h, DNode*& tail, int k, int count) 
{
    for (int i = 0; i < count; i++) 
    {
        dEraseAt(h, tail, k);
    }
}
// Сортировка вставками
void dSort(DNode*& h, DNode*& tail, bool asc) 
{
    DNode* s = NULL;
    DNode* last = NULL;
    while (h != NULL) 
    {
        DNode* t = h;
        h = h->next;
        DNode* p = s;
        while (p != NULL && (asc ? p->data <= t->data : p->data >= t->data))
        {
            p = p->next;
        }
        if (p == NULL) 
        {
            t->prev = last;
            t->next = NULL;
            if (last != NULL) 
            {
                last->next = t;
            }
            else 
            {
                s = t;
            }
            last = t;
        } else 
        {
            t->next = p;
            t->prev = p->prev;
            if (p->prev != NULL) 
            {
                p->prev->next = t;
            }
            else 
            {
                s = t;
            }
            p->prev = t;
        }
    }
    h = s;
    tail = last;
}
// Удвоение списка
void dDouble(DNode*& h, DNode*& tail) 
{
    DNode* t = h;
    while (t != NULL) 
    {
        DNode* p = new DNode{t->data, t->next, t};
        if (t->next != NULL) 
        {
            t->next->prev = p;
        }
        else 
        {
            tail = p;
        }
        t->next = p;
        t = p->next;
    }
}
// Вывод списка
void dPrint(DNode* h) 
{
    while (h != NULL) 
    {
        cout << h->data << " ";
        h = h->next;
    }
    cout << endl;
}
// Очистка списков
void dClear(DNode*& h, DNode*& tail) 
{
    while (h != NULL) 
    {
        DNode* t = h;
        h = h->next;
        delete t;
    }
    tail = NULL;
}
// ГЛАВНАЯ ФУНКЦИЯ
int main() 
{
    Node* h = NULL;
    DNode* dh = NULL;
    DNode* tail = NULL;
    int n, x, k, count, a;
    cout << "The number of elements: ";
    cin >> n;

    cout << "elements: ";
    for (int i = 0; i < n; i++) 
    {
        cin >> x;
        pushBack(h, x);
        dPushBack(dh, tail, x);
    }

    cout << "\nInitial lists:\n";
    printList(h);
    dPrint(dh);

    cout << "\nAdding to the beginning: ";
    cin >> x;
    pushFront(h, x);
    dPushFront(dh, tail, x);
    printList(h);
    dPrint(dh);

    cout << "Adding to the end: ";
    cin >> x;
    pushBack(h, x);
    dPushBack(dh, tail, x);
    printList(h);
    dPrint(dh);

    cout << "Index and number for insertion: ";
    cin >> k >> x;
    insertAt(h, k, x);
    dInsertAt(dh, tail, k, x);
    printList(h);
    dPrint(dh);

    cout << "The number, before which to insert, and the new number: ";
    cin >> a >> x;
    insertBefore(h, a, x);
    dInsertBefore(dh, tail, a, x);
    printList(h);
    dPrint(dh);

    cout << "The number, after which to insert, and the new number: ";
    cin >> a >> x;
    insertAfter(h, a, x);
    dInsertAfter(dh, tail, a, x);
    printList(h);
    dPrint(dh);

    cout << "Index and the number of elements to be deleted: ";
    cin >> k >> count;
    eraseK(h, k, count);
    dEraseK(dh, tail, k, count);
    printList(h);
    dPrint(dh);

    cout << "Index and the number of elements to be added: ";
    cin >> k >> count;
    cout << "The elements: ";
    for (int i = 0; i < count; i++) 
    {
        cin >> x;
        insertAt(h, k + i, x);
        dInsertAt(dh, tail, k + i, x);
    }
    printList(h);
    dPrint(dh);

    cout << "\nSorting in ascending order:\n";
    sortList(h, true);
    dSort(dh, tail, true);
    printList(h);
    dPrint(dh);

    cout << "Sorting in descending order:\n";
    sortList(h, false);
    dSort(dh, tail, false);
    printList(h);
    dPrint(dh);

    cout << "Doubling the lists:\n";
    doubleList(h);
    dDouble(dh, tail);
    printList(h);
    dPrint(dh);

    clearList(h);
    dClear(dh, tail);

    return 0;
}