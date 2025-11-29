//
// Created by user on 29.11.2025.
//

#ifndef DZ_LISTS_HEADER_H
#define DZ_LISTS_HEADER_H
#include <iostream>
#include <map>
#include <fstream>
#include <vector>


struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
};
struct List {
    Node* head = nullptr;
    Node* last = nullptr;
    int size;
    int type = 0;
};

std::vector <int> Parsed_El(std::string str); //1,2,3,4
void add_elem(List& list, int k);
void print(List list);
void writeToFile(const List& list, const std::string& filename);
void readFromFile(List& list, const std::string& filename);
std::vector<int> find_el(List list, int el);
void remove_el(List& list, int el);
void clear(List& list);
#endif //DZ_LISTS_HEADER_H