#ifndef MYLIST_HPP
#define MYLIST_HPP

#include <cstddef>
#include <stdexcept>

template<typename ValueType>
class MyList
{
private:
    struct Node {
        ValueType data;
        Node* prev;
        Node* next;
        Node(const ValueType& val, Node* p = nullptr, Node* n = nullptr) : data(val), prev(p), next(n) {}
    };
    Node* head_node;
    Node* tail_node;
    int sz;

    Node* get_node(int index) const {
        if (index < 0 || index >= sz) return nullptr;
        Node* curr;
        if (index < sz / 2) {
            curr = head_node;
            for (int i = 0; i < index; ++i) curr = curr->next;
        } else {
            curr = tail_node;
            for (int i = sz - 1; i > index; --i) curr = curr->prev;
        }
        return curr;
    }

public:
    MyList() : head_node(nullptr), tail_node(nullptr), sz(0) {}

    MyList(MyList &&obj) noexcept : head_node(obj.head_node), tail_node(obj.tail_node), sz(obj.sz) {
        obj.head_node = obj.tail_node = nullptr;
        obj.sz = 0;
    }

    MyList(const MyList &obj) : head_node(nullptr), tail_node(nullptr), sz(0) {
        for (Node* curr = obj.head_node; curr != nullptr; curr = curr->next) {
            push_back(curr->data);
        }
    }

    ~MyList() {
        clear();
    }

    MyList& operator=(const MyList& obj) {
        if (this != &obj) {
            clear();
            for (Node* curr = obj.head_node; curr != nullptr; curr = curr->next) {
                push_back(curr->data);
            }
        }
        return *this;
    }

    MyList& operator=(MyList&& obj) noexcept {
        if (this != &obj) {
            clear();
            head_node = obj.head_node;
            tail_node = obj.tail_node;
            sz = obj.sz;
            obj.head_node = obj.tail_node = nullptr;
            obj.sz = 0;
        }
        return *this;
    }

    void push_back(const ValueType &value) {
        Node* new_node = new Node(value, tail_node, nullptr);
        if (tail_node) {
            tail_node->next = new_node;
        } else {
            head_node = new_node;
        }
        tail_node = new_node;
        sz++;
    }

    void pop_back() {
        if (!tail_node) return;
        Node* temp = tail_node;
        tail_node = tail_node->prev;
        if (tail_node) {
            tail_node->next = nullptr;
        } else {
            head_node = nullptr;
        }
        delete temp;
        sz--;
    }

    void push_front(const ValueType &value) {
        Node* new_node = new Node(value, nullptr, head_node);
        if (head_node) {
            head_node->prev = new_node;
        } else {
            tail_node = new_node;
        }
        head_node = new_node;
        sz++;
    }

    void pop_front() {
        if (!head_node) return;
        Node* temp = head_node;
        head_node = head_node->next;
        if (head_node) {
            head_node->prev = nullptr;
        } else {
            tail_node = nullptr;
        }
        delete temp;
        sz--;
    }

    ValueType &front() const {
        return head_node->data;
    }

    ValueType &back() const {
        return tail_node->data;
    }

    void insert(int index, const ValueType &value) {
        if (index <= 0) {
            push_front(value);
        } else if (index >= sz) {
            push_back(value);
        } else {
            Node* curr = get_node(index);
            Node* new_node = new Node(value, curr->prev, curr);
            curr->prev->next = new_node;
            curr->prev = new_node;
            sz++;
        }
    }

    void erase(int index) {
        if (index < 0 || index >= sz) return;
        if (index == 0) {
            pop_front();
        } else if (index == sz - 1) {
            pop_back();
        } else {
            Node* curr = get_node(index);
            curr->prev->next = curr->next;
            curr->next->prev = curr->prev;
            delete curr;
            sz--;
        }
    }

    int size() const {
        return sz;
    }

    bool empty() const {
        return sz == 0;
    }

    void clear() {
        while (head_node) {
            Node* temp = head_node;
            head_node = head_node->next;
            delete temp;
        }
        tail_node = nullptr;
        sz = 0;
    }

    void link(const MyList &obj) {
        for (Node* curr = obj.head_node; curr != nullptr; curr = curr->next) {
            push_back(curr->data);
        }
    }

    MyList cut(int index) {
        MyList result;
        if (index <= 0) {
            result.head_node = head_node;
            result.tail_node = tail_node;
            result.sz = sz;
            head_node = tail_node = nullptr;
            sz = 0;
        } else if (index >= sz) {
            // result is empty
        } else {
            Node* curr = get_node(index);
            result.head_node = curr;
            result.tail_node = tail_node;
            result.sz = sz - index;

            tail_node = curr->prev;
            tail_node->next = nullptr;
            curr->prev = nullptr;
            sz = index;
        }
        return result;
    }
};

#endif
