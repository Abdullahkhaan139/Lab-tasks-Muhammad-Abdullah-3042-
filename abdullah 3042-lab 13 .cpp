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
	set()
	{
		count = 0;
		head = new node;
		head->parent = head->left = head->right = head;
	}
	set(const set& S)
	{
		count = 0;
		head = new node;
		head->parent = head->left = head->right = head;
		*this = S;
	}
	void clear_r(node* p)
	{
		if (p == head)
		{
			return;
		}
		clear_r(p->left);
		clear_r(p->right);
		delete p;
	}
	set& operator=(const set& st)
	{
		if (this == &st)
		{
			return *this;
		}
		clear();
		node* ptr;
		ptr = st.head->parent;
		while (ptr != st.head)
		{
			insert(ptr->val);
			if (ptr->left != st.head)
			{
				ptr = ptr->left;
			}
			else if (ptr->right != st.head)
			{
				ptr = ptr->right;
			}
			else
			{
				while (ptr != st.head)
				{
					node* p;
					p = ptr->parent;
					if (p == st.head)
					{
						ptr = st.head;
						break;
					}
					if (ptr == p->left && p->right != st.head)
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
	void insert(const T& value)
	{
		node* temp;
		temp = new node;
		temp->val = value;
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
				if (ptr->val == value)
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

	// iterator class
	class iterator
	{
	private:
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
	iterator begin()
	{
		return iterator(head->left, head);
	}

	iterator end()
	{
		return iterator(head, head);
	}
	void clear()
	{
		clear_r(head->parent);

		head->parent = head;
		head->left = head;
		head->right = head;

		count = 0;
	}
};
int main()
{
	set<int> s1, s2;
	s1.insert(56);
	s1.insert(65);
	s1.insert(32);
	s1.insert(21);
	s1.insert(2);
	s1.insert(90);
	s1.insert(50);
	s1.insert(15);
	s1.insert(20);

	s2 = s1;
	set<int> s3 = s1;

	return 0;
}