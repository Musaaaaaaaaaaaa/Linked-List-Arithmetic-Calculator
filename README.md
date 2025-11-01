# 🧮 Linked List Arithmetic Calculator

This project implements a **linked list–based arithmetic calculator** that performs mathematical operations (addition, subtraction, multiplication, division) while maintaining a running total and complete operation history.  
It demonstrates strong understanding of **data structures, object-oriented programming**, and **memory management**.

---

## 🚀 Features
- **Dynamic Linked List Structure** — Stores and manages each arithmetic operation as a node.  
- **Supported Operations:** Addition, Subtraction, Multiplication, Division.  
- **Running Total Tracking** — Keeps a cumulative result of all operations performed.  
- **Undo Functionality** — Removes the last operation from the history dynamically.  
- **Formatted Output** — Displays operation history with fixed decimal precision.  

---

## 🧠 Learning Objectives
- Apply **linked list concepts** for dynamic data management.  
- Practice **class design, encapsulation, and operator logic** in C++.  
- Learn **pointer manipulation, node traversal**, and memory safety.  
- Implement **state tracking** through recursive or iterative list updates.  

---

## ⚙️ Implementation Details
- Each arithmetic operation is represented as a **node** in the linked list.  
- The calculator maintains:
  - A **head pointer** to track the start of operations.
  - A **tail pointer** for appending new operations.
  - A **total** variable to maintain the current result.  
- “Undo” removes the most recent operation node and recalculates the total.  
- Results are printed using fixed precision formatting.

---

## 🧩 Example Usage
```cpp
CalcList calc;
calc.newOperation('+', 5);
calc.newOperation('*', 2);
calc.newOperation('-', 3);
cout << calc.toString(2);  // Outputs operation list with 2-decimal precision
calc.removeLastOperation(); // Undo last operation
