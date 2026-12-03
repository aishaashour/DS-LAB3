#include <iostream>
#include <vector>

using namespace std;
// Implement Bubble sort & selection sort on linked list

class Node
{
public:
    int data;
    int index; /// to save index to use in binary search
    Node* prev;
    Node* next;

    Node(int data, int index)
    {
        this->data = data;
        this->index = index;
        prev = next = NULL;
    }
};

class LinkedList
{
    Node* head;
    Node* tail;
    vector<Node*> nodes;  /// to save pointer to each node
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
        Node* node = new Node(data, index);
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
        nodes.push_back(node);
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

        nodes.erase(nodes.begin() + node->index);

        /// Update indexes
        for(int i = node->index; i < index - 1; i++)
        {
            nodes[i]->index = i;
        }

        delete node;
        index--;
    }

    ~LinkedList()
    {
        Node* current = head;
        while(current != NULL)
        {
            Node* oldCurrent = current;
            current = current->next;
            delete oldCurrent;
        }

        nodes.clear();
        head = tail = NULL;
        index = 0;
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

        return nodes[i]->data;
    }

    int operator[](int i)
    {
        if(i<0 || i>=index)
        {
            cout<<"Error: out of range\n";
            return -1;
        }

        return nodes[i]->data;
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

    bool BinarySearch(int data)
    {
        int left = 0;
        int right = index - 1;

        while(left <= right)
        {
            int mid = left + (right - left) / 2;
            Node* middle = nodes[mid];

            if(middle->data == data)
                return true;

            else if(data < middle->data)
                right = mid - 1;

            else
                left = mid + 1;
        }

        return false;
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

    cout << "Before sorting:\n";
    l.display();

    l.BubbleSort();

    cout << "After Sort:\n";
    l.display();

    cout << "Search 4: ";
    l.BinarySearch(4)?cout<<"element found\n":cout<<"Not found\n";
    cout << "Search 9: ";
    l.BinarySearch(9)?cout<<"element found\n":cout<<"Not found\n";

    cout << "\nRemoving 4:\n";
    l.removeNode(4);
    l.display();

    cout << "Search 4: ";
    l.BinarySearch(4)?cout<<"element found\n":cout<<"Not found\n";

    return 0;
}
