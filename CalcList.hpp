//Moosa Shehzad Abbasi: U37033529
#ifndef CALCLIST_HPP
#define CALCLIST_HPP

#include "CalcListInterface.hpp"  //brings in FUNCTIONS and pure virtuals
#include <string>

class CalcList : public CalcListInterface {
private:
    struct Node {
        FUNCTIONS func;
        double operand;
        double priorTotal;
        double afterTotal;
        Node* next;
        Node(FUNCTIONS f, double op, double before, double after, Node* n)
            : func(f), operand(op), priorTotal(before), afterTotal(after), next(n) {}
    };

    Node* head = nullptr;          //most recent operation at the front
    unsigned int count = 0;        //number of operations
    double runningTotal = 0.0;     //current total

    static double apply(FUNCTIONS func, double lhs, double rhs);
    static const char* symbol(FUNCTIONS func);

public:
    CalcList();
    ~CalcList();

    void newOperation(const FUNCTIONS func, const double operand) override;
    void removeLastOperation() override;
    double total() const override;
    std::string toString(unsigned short precision) const override; //must be unsigned short
};

#endif //CALCLIST_HPP
