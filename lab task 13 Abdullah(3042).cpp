#include <iostream>
using namespace std;

template <typename T>
class set
{
    int count;


    struct node
    {
        T val;
        node* left, * right, * parent;

        node()
        {

            left = right = parent = nullptr;
        }
    };

    node* head;

public:

    set(const set& S)
    {
        count = 0;
        head = new node;
        head->parent = head->left = head->right = head;
        *this = S;
    }

    void clear_r(node* ptr)
    {
        if (ptr == head)
        {
            return;
        }

        clear_r(ptr->left);
        clear_r(ptr->right);

        delete ptr;
    }
  

    // Iterator Class
    class iterator
    {
        node* ptr;
        node* head;
       

    public:

        iterator(node* p, node* h)
        {
            ptr = p;
            head = h;
        }

        T& operator*()
        {
            return ptr->val;
        }
       

        bool operator==(const iterator& other) const
        {
            return ptr == other.ptr;
        }

        bool operator!=(const iterator& other) const
        {
            return ptr != other.ptr;
        }
    };

    set()
    {
        count = 0;

        head = new node;
        head->parent = head->left = head->right = head;
    }
    void clear()
    {
        clear_r(head->parent);

        head->parent = head;
        head->left = head;
        head->right = head;

        count = 0;
    }
    void insert(const T& val)
    {
        node* temp;
        temp = new node;
        temp->val = val;
        temp->left = temp->right = head;

        if (head->parent == head)
        {
            head->parent = temp;
            temp->parent = head;
            head->left = head->right = temp;
            count++;
            return;
        }
        else
        {
            node* ptr;
            ptr = head->parent;

            while (ptr != head)
            {
                if (ptr->val == val)
                {
                    delete temp;
                    return;
                }

                if (ptr->val > temp->val)
                {
                    if (ptr->left == head)
                    {
                        ptr->left = temp;
                        temp->parent = ptr;
                        break;
                    }
                    else
                    {
                        ptr = ptr->left;
                    }
                }
                else
                {
                    if (ptr->right == head)
                    {
                        ptr->right = temp;
                        temp->parent = ptr;
                        break;
                    }
                    else
                    {
                        ptr = ptr->right;
                    }
                }
            }

            if (temp->val < head->left->val)
            {
                head->left = temp;
            }

            if (temp->val > head->right->val)
            {
                head->right = temp;
            }
        }

        count++;
    }

     iterator begin()
    {
        return iterator(head->left, head);
    }

    iterator end()
    {
        return iterator(head, head);
    }




    set& operator=(const set& S)
    {
        if (this == &S)
        {
            return *this;
        }
        clear();
        node* ptr;
        ptr = S.head->parent;
        while (ptr != S.head)
        {
            insert(ptr->val);
            if (ptr->left != S.head)
            {
                ptr = ptr->left;
            }
            else if (ptr->right != S.head)
            {
                ptr = ptr->right;
            }
            else
            {
                while (ptr != S.head)
                {
                    node* p;
                    p = ptr->parent;
                    if (p == S.head)
                    {
                        ptr = S.head;
                        break;
                    }
                    if (ptr == p->left && p->right != S.head)
                    {
                        ptr = p->right;
                        break;
                    }
                    ptr = p;
                }
            }
        }
        return *this;
    }

    iterator erase(iterator P)
    {
        node* ptr = P.ptr;

        if (ptr->left == head && ptr->right == head)
        {
            node* parent = ptr->parent;

            if (ptr == parent->left)
            {
                parent->left = head;
            }
            else
            {
              pa
};
int main()
{
    set<int> s,s2;
    s.insert(2);
    s.insert(21);
    s.insert(56);
    s.insert(76);
    s.insert(98);
    s.insert(56);
    s.insert(34);

    s2 = s;
    set<int> s3= s;


}