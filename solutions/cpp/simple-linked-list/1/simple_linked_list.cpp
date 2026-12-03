#include "simple_linked_list.h"

#include <stdexcept>

namespace simple_linked_list {

std::size_t List::size() const {
    // TODO: Return the correct size of the list.
    std::size_t size = 0;
    for (Element* current = head; current != nullptr; current = current->next) {
        size++;
    }
    return size;
}

void List::push(int entry) {
    // TODO: Implement a function that pushes an Element with `entry` as data to
    // the front of the list.
    Element* new_element = new Element{entry};
    new_element->next = head;
    head = new_element;
    ++current_size;
}

int List::pop() {
    // TODO: Implement a function that returns the data value of the first
    // element in the list then discard that element.
    if (head == nullptr) {
        throw std::runtime_error("Cannot pop from an empty list");
    }
    int data = head->data;
    Element* temp = head;
    head = head->next;
    delete temp;
    --current_size;
    return data;
}

void List::reverse() {
    // TODO: Implement a function to reverse the order of the elements in the
    // list.
    Element* prev = nullptr;
    Element* current = head;
    Element* next = nullptr;

    while (current != nullptr) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    head = prev;
}

List::~List() {
    // TODO: Ensure that all resources are freed on destruction
    while (head != nullptr) {
        Element* temp = head;
        head = head->next;
        delete temp;
    }
}

}  // namespace simple_linked_list
