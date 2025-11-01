//Moosa Shehzad Abbasi: U37033529
//Implements a linked list–based calculator that supports arithmetic operations, undo, and history output.

#include "CalcList.hpp"
#include "CalcListInterface.hpp"
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <vector>
#include <algorithm>

CalcList::CalcList() : head(nullptr), count(0), runningTotal(0.0) {}

CalcList::~CalcList() {
    while (head) {
        Node* t = head;
        head = head->next;
        delete t;
    }
}

double CalcList::apply(FUNCTIONS func, double lhs, double rhs) {
    switch (func) {
        case ADDITION:        return lhs + rhs;
        case SUBTRACTION:     return lhs - rhs;
        case MULTIPLICATION:  return lhs * rhs;
        case DIVISION:
            if (rhs == 0.0) throw std::invalid_argument("Cannot Divide By Zero");
            return lhs / rhs;
        default:
            throw std::invalid_argument("Unknown function");
    }
}
const char* CalcList::symbol(FUNCTIONS func) {
    switch (func) {
        case ADDITION:        return "+";
        case SUBTRACTION:     return "-";
        case MULTIPLICATION:  return "*";
        case DIVISION:        return "/";
        default:              return "?";
    }
}
//adds a new operation to the list and updates running total
void CalcList::newOperation(const FUNCTIONS func, const double operand) {
    double before = runningTotal;
    double after  = apply(func, before, operand);
    runningTotal  = after;
    head = new Node(func, operand, before, after, head); //push front (most recent)
    ++count;
}
//removes the most recent operation and restores the previous total
void CalcList::removeLastOperation() {
    if (!head) throw std::runtime_error("No Operations to Remove");
    Node* t = head;
    head = head->next;
    runningTotal = t->priorTotal; //revert
    --count;
    delete t;
}
//returns the current running total
double CalcList::total() const {
    return runningTotal;
}
//returns a string of all operations (oldest → newest) with fixed precision
std::string CalcList::toString(unsigned short precision) const {
    std::ostringstream out;
    out.setf(std::ios::fixed);
    out << std::setprecision(precision);

    //print from oldest -> newest, numbered from 1
    std::vector<const Node*> order;
    order.reserve(count);
    for (const Node* p = head; p; p = p->next) order.push_back(p);
    std::reverse(order.begin(), order.end());

    for (size_t i = 0; i < order.size(); ++i) {
        const Node* n = order[i];
        out << (i + 1) << ": "
            << n->priorTotal << symbol(n->func) << n->operand
            << "=" << n->afterTotal;
        if (i + 1 < order.size()) out << "\n";
    }
    return out.str();
}
