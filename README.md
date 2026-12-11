# Bakery Production Management System (CS212 - Data Structures)

A console-based C++ application developed for the **CS212 Data Structures** course to manage bakery recipes, customer orders, oven baking queues, and finished production batches using manual data structure implementations.

## Overview

The system simulates a bakery production workflow with an interactive text menu (`0`–`12`), input validation, and custom data structures built from scratch in C++:
- **Linked List:** Stores and manages bakery recipes (add, delete, update bake time, display, and sort by name).
- **Binary Search Tree (BST):** Stores and indexes customer orders by order number for searching, cancellation/deletion, and traversal (`Inorder`, `Preorder`, `Postorder`).
- **Queue:** Manages waiting orders scheduled for the oven in First-In, First-Out (FIFO) order.
- **Stack:** Tracks completed/baked batches in Last-In, First-Out (LIFO) order and supports undoing the last finished batch back to the oven queue.

## Repository Structure

```text
Bakery_Production/
├── Source_Code/
│   └── main.cpp           # C++ source implementation
├── Tests/
│   └── test_cases.txt     # Documented test scenarios and expected outputs
├── screen/                # Console execution screenshots (or Screenshots/)
├── Report/                # 10-section project report
└── README.md              # Project overview and usage instructions
