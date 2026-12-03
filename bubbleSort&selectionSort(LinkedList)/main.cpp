#include <iostream>

using namespace std;
// Implement Bubble sort & selection sort on linked list

class Node
{
public:
    Node* prev;
    Node* next;
    int data;
    Node(int data)
    {
        this->data = data;
        this->next = NULL;
        this->prev = NULL;
    }
};

class LinkedList
{
    Node* head;
    Node* tail;
    int index; // size
    Node* getNodeUsingData(int data)
    {
        Node* current = head;
        while(current != NULL)
        {
            if(current->data == data)
            {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }
public:
    LinkedList()
    {
        head = tail = NULL;
        index = 0;
    }
    void add(int data)
    {
        Node* node = new Node(data);
        // first node
        if(head == NULL)
        {
            head = tail = node;
            node->next = NULL;
            node->prev = NULL;
        }
        else
        {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        index++;
    }
    void display()
    {
        Node* current = head;
        // no nodes
        if(current == NULL)
        {
            cout<<"Linked List is empty\n";
            return;
        }
        while(current != NULL)
        {
            cout<<current->data<<'\t';
            current = current->next;
        }
        cout<<'\n';
    }
    bool searchNodeByData(int data)
    {
        Node* node = getNodeUsingData(data);
        if(node == NULL)
        {
            return false;
        }
        else
        {
            return true;
        }
    }
    void removeNode(int data)
    {
        Node* node = getNodeUsingData(data);
        if(node == NULL)
        {
            cout<<"Element not found\n";
            return;
        }

        if(node == head)   // remove first
        {
            if(tail == node)
            {
                tail = head = NULL;
            }
            else
            {
                head = head->next;
                head->prev = NULL;
            }
        }
        else if(node == tail)  // remove last
        {
            tail = node->prev;
            tail->next = NULL;
        }
        else    // remove middle
        {
            Node* C = node->next;
            Node* B = node->prev;
            C->prev = B;
            B->next = C;
        }
        delete node;
        index--;
    }

    ~LinkedList()
    {
        Node* current = head;
        Node* oldCurrent = NULL;
        while(current != NULL)
        {
            oldCurrent = current;
            current = current->next;
            delete oldCurrent;
        }
        head = tail = NULL;
        index=0;
    }

    int GetCount()
    {
        return index;
    }
    int GetDataByIndex(int i)
    {
        if(i<0 || i>=index)
        {
            cout<<"Error: out of range\n";
            return -1;
        }
        Node* current = head;
        int c = 0;
        while(c!=i)
        {
            current=current->next;
            c++;
        }
        return current->data;
    }

    int operator[](int i)
    {
        if(i<0 || i>=index)
        {
            cout<<"Error: out of range\n";
            return -1;
        }
        Node* current = head;
        int c = 0;
        while(c!=i)
        {
            current=current->next;
            c++;
        }
        return current->data;
    }

    /// BUBBLE SORT
    void BubbleSort()
    {
        bool flag = false;

        for(int counter=0; counter<index-1 && flag==false; counter++)
        {
            flag = true;
            Node* current = head;
            int c = 0;

            while(c < index-1-counter)
            {
                if(current->data > current->next->data)
                {
                    /// Swap the data
                    int temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                    flag = false;
                }
                current = current->next;
                c++;
            }
        }
    }

    /// SELECTION SORT
    void selectionSort()
    {
        Node* current = head;

        for(int counter = 0; counter < index - 1; counter++)
        {
            Node* minNode = current;
            Node* temp = current->next;

            while(temp != NULL)
            {
                if(temp->data < minNode->data)
                {
                    minNode = temp;
                }
                temp = temp->next;
            }

            /// Swap data
            int tempData = current->data;
            current->data = minNode->data;
            minNode->data = tempData;

            current = current->next;
        }
    }
};

int main()
{
    LinkedList l;
    l.add(5);
    l.add(4);
    l.add(1);
    l.add(8);
    l.add(2);
    l.display();
    l.BubbleSort();
    cout<<"after bubble sort : ";
    l.display();

    LinkedList l2;
    l2.add(5);
    l2.add(4);
    l2.add(1);
    l2.add(8);
    l2.add(2);
    l2.display();
    cout<<"\nafter selection sort : ";
    l2.selectionSort();
    l2.display();

    return 0;
}
