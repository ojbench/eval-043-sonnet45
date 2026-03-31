#include <iostream>
#include <cstdio>
using namespace std;

namespace LIST
{

struct NODE
{
    int data;
    NODE *next;
    NODE *prev;
};

NODE *head = nullptr, *tail = nullptr;
int len = 0;

void Pre()
{
    head = nullptr;
    tail = nullptr;
    len = 0;
}

NODE* move(int i)
{
    if (i < 0 || i >= len)
    {
        return nullptr;
    }

    NODE *current = nullptr;
    if (i < len / 2)
    {
        current = head;
        for (int j = 0; j < i; ++j)
        {
            current = current->next;
        }
    }
    else
    {
        current = tail;
        for (int j = len - 1; j > i; --j)
        {
            current = current->prev;
        }
    }
    return current;
}

void insert(int i, int x)
{
    NODE *newNode = new NODE;
    newNode->data = x;
    newNode->next = nullptr;
    newNode->prev = nullptr;

    if (len == 0)
    {
        head = newNode;
        tail = newNode;
    }
    else if (i == 0)
    {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    else if (i == len)
    {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
    else
    {
        NODE *current = move(i);
        newNode->next = current;
        newNode->prev = current->prev;
        current->prev->next = newNode;
        current->prev = newNode;
    }

    len++;
}

void remove(int i)
{
    if (i < 0 || i >= len)
    {
        return;
    }

    NODE *toRemove = nullptr;

    if (len == 1)
    {
        toRemove = head;
        head = nullptr;
        tail = nullptr;
    }
    else if (i == 0)
    {
        toRemove = head;
        head = head->next;
        head->prev = nullptr;
    }
    else if (i == len - 1)
    {
        toRemove = tail;
        tail = tail->prev;
        tail->next = nullptr;
    }
    else
    {
        toRemove = move(i);
        toRemove->prev->next = toRemove->next;
        toRemove->next->prev = toRemove->prev;
    }

    delete toRemove;
    len--;
}

int Get_length()
{
    return len;
}

int Query(int i)
{
    if (i < 0 || i >= len)
    {
        return -1;
    }

    NODE *current = move(i);
    return current->data;
}

void Print()
{
    if (len == 0)
    {
        cout << -1 << endl;
        return;
    }

    NODE *current = head;
    while (current != nullptr)
    {
        cout << current->data;
        if (current->next != nullptr)
        {
            cout << " ";
        }
        current = current->next;
    }
    cout << endl;
}

void Clear()
{
    NODE *current = head;
    while (current != nullptr)
    {
        NODE *next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
    tail = nullptr;
    len = 0;
}

}

int n;
int main()
{
    cin >> n;
    int op, x, p, ans;
    LIST::Pre();
    for (int _=0;_<n;++_)
    {
        cin >> op;
        switch(op)
        {
            case 0:
                ans = LIST::Get_length();
                cout << ans << endl;
                break;
            case 1:
                cin >> p >> x;
                LIST::insert(p,x);
                break;
            case 2:
                cin >> p;
                ans = LIST::Query(p);
                cout << ans << endl;
                break;
            case 3:
                cin >> p;
                LIST::remove(p);
                break;
            case 4:
                LIST::Print();
                break;
        }
    }
    LIST::Clear();
    return 0;
}
