#include "header.h"
void add_elem(List& list, int k) {
    switch (list.type) {
        case 1:{
            Node* new_node = new Node{k,nullptr,nullptr};
            if (list.head == nullptr){
                list.last = new_node;
                list.head = list.last;
                list.last->next = nullptr;
                return;
            }
            list.last->next = new_node;
            list.last = new_node;
            list.last->next = nullptr;
        }
            break;
        case 2: {
            Node* new_node = new Node{k,nullptr,nullptr};
            if (list.head == nullptr){
                list.last = new_node;
                list.head = list.last;
                list.last->next = nullptr;
                return;
            }
            new_node->prev = list.last;
            list.last->next = new_node;
            list.last = new_node;
            list.last->next = nullptr;
        }
            break;
        case 3: {
            Node* new_node = new Node{k,nullptr,nullptr};
            if (list.head == nullptr){
                list.last = new_node;
                list.head = list.last;
                list.last->next = list.head;
                return;
            }
            list.last->next = new_node;
            list.last = new_node;
            list.last->next = list.head;
        }
            break;
        case 4: {
            Node* new_node = new Node{k,nullptr,nullptr};
            if (list.head == nullptr){
                list.last = new_node;
                list.head = list.last;
                list.last->next = list.head;
                return;
            }
            new_node->prev = list.last;
            list.last->next = new_node;
            list.last = new_node;
            list.last->next = list.head;
            list.head->prev = list.last;
        }
            break;
    }
}

void print(List list) {
    if (list.head == nullptr && list.last == nullptr) {
        std::cout << "Список пуст" << '\n';
        return;
    }
    else {
        if (list.type == 1 || list.type == 2) {
            while (list.head!=nullptr) {
                std::cout << list.head->data << " ";
                list.head = list.head->next;
            }
        }
        else {
            Node *curr = list.head;
            do {
                std::cout << curr->data << " ";
                curr = curr->next;
            } while (curr != list.head);
        }
    }
}
void writeToFile(const List& list, const std::string& filename) {
    std::ofstream out(filename);
    if (list.head!=nullptr && list.last!=nullptr) {
        switch (list.type) {
            case 1: {
                out << ">";
            }break;
            case 2: {
                out << "<>";
            }break;
            case 3: {
                out << ">0";
            }break;
            case 4: {
                out << "<>0";
            }break;
        }
        out << '\n';
        Node* cur = list.head;
        if (list.head == list.last) {
            out << list.head->data;
            return;
        }
        while (cur!=list.last) {
                out<<cur->data<<' ';
                cur = cur -> next;
        }
        out<<list.last->data;
    }
    out.close();
}

void readFromFile(List& list, const std::string& filename) {
    if (list.head != nullptr && list.last != nullptr) {
        std::cout << "Ошибка";
        return;
    }
    std::ifstream in(filename);
    std::string line;
    bool flag = 0;
    std::vector <int> values;
    while (std::getline(in,line)) {
        if (flag==0) {
            if (line == ">") {
                list.type = 1;
            }
            else if (line == "<>") {
                list.type = 2;
            }
            else if (line == ">0") {
                list.type = 3;
            }
            else {
                list.type = 4;
            }
            flag = 1;
        }
        else {
            line+=' ';
            std::string buf;
            for (int i = 0; i < size(line); i++) {
                if (line[i]!=' ') {
                    buf+=line[i];
                }
                else {
                    values.push_back(std::stoi(buf));
                    buf.clear();
                }
            }
        }
    }
    for (auto n: values){add_elem(list,n);}
}
std::vector<int> find_el(List list, int el) {
    std::vector<int> positions;
    Node* curr = list.head;
    int pos = 0;
    if (list.type == 3 || list.type == 4) {
        do {
            if (el == curr->data) {
                positions.push_back(pos);
            }
            pos++;
            curr = curr->next;
        } while (curr != list.head);
    }
    else {
        while (curr != nullptr) {
            if (el == curr->data) {
                positions.push_back(pos);
            }
            pos++;
            curr = curr->next;
        }
    }
    return positions;
}
void remove_el(List& list, int el) {
    if (list.head==list.last) {
        delete list.head;
        list.head = nullptr;
        list.last = nullptr;
        return;
    }
    else{
        if (!find_el(list,el).empty()) {
        Node* curr = list.head;
        while (curr->data != el) {
            curr = curr -> next;
        }
        switch (list.type){
            case 1: {
                if (curr == list.head) {
                    list.head = curr->next;
                    delete curr;
                    curr = nullptr;
                }
                else if (curr->next==nullptr) {
                    Node* curr_bef = list.head;
                    while (curr_bef->next != curr) {
                        curr_bef = curr_bef -> next;
                    }
                    curr_bef->next = nullptr;
                    list.last = curr_bef;
                    delete curr;
                    curr = nullptr;
                }
                else {
                    Node* curr_bef = list.head;
                    while (curr_bef->next != curr) {
                        curr_bef = curr_bef -> next;
                    }
                    curr_bef->next = curr -> next;
                    delete curr;
                    curr = nullptr;
                }
            }break;
            case 2:{
                if (curr == list.head) {
                    list.head = curr->next;
                    curr->next -> prev = nullptr;
                    delete curr;
                    curr = nullptr;
                }
                else if (curr->next==nullptr) {
                    Node* curr_bef = curr -> prev;
                    curr_bef->next = nullptr;
                    list.last = curr_bef;
                    delete curr;
                    curr = nullptr;
                }
                else {
                    Node* curr_bef = curr -> prev;
                    curr_bef->next = curr -> next;
                    curr -> next -> prev = curr_bef;
                    delete curr;
                    curr = nullptr;
                }
            }break;
            case 3: {
                if (curr == list.head) {
                    list.head = curr->next;
                    list.last -> next = list.head;
                    delete curr;
                    curr = nullptr;
                }
                else if (curr->next==list.head) {
                    Node* curr_bef = list.head;
                    while (curr_bef->next != list.last) {
                        curr_bef = curr_bef -> next;
                    }
                    curr_bef->next = list.head;
                    list.last = curr_bef;
                    delete curr;
                    curr = nullptr;
                }
                else {
                    Node* curr_bef = list.head;
                    while (curr_bef->next != curr) {
                        curr_bef = curr_bef -> next;
                    }
                    curr_bef->next = curr -> next;
                    delete curr;
                    curr = nullptr;
                }
            }break;
            case 4: {
                if (curr == list.head) {
                    list.head = curr->next;
                    list.last->next= list.head;
                    list.head -> prev = list.last;
                    delete curr;
                    curr = nullptr;
                }
                else if (curr->next==list.head) {
                    Node* curr_bef = curr -> prev;
                    curr_bef->next = list.head;
                    list.head -> prev = curr_bef;
                    delete curr;
                    curr = nullptr;
                }
                else {
                    Node* curr_bef = curr -> prev;
                    curr_bef->next = curr -> next;
                    curr -> next -> prev = curr_bef;
                    delete curr;
                    curr = nullptr;
                }
            }; break;
        }
            list.size--;
        }
    }
}

void clear(List& list){
    if (list.head == nullptr) {
        list.last = nullptr;
        return;
    }
    Node* cur = list.head;
    while (cur!=list.last) {
        Node* p = cur;
        cur = cur -> next;
        delete p;
    }
    delete list.last;
    list.head = nullptr;
    list.last = nullptr;
    list.size = 0;
}

std::vector <int> Parsed_El(std::string str) {
    str+=',';
    std::vector<int> res;
    std::string buf;
    for (auto n: str) {
        if (n!=',') {
            buf += n;
        }
        else {
            res.push_back(std::stoi(buf));
            buf.clear();
        }
    }
    return res;
}