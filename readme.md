# Neural Network Framework in C++ with Custom Data Structures

This repository contains a C++ implementation of a lightweight **Neural Network framework** built on top of **custom data structures and numerical computation utilities**.

The project integrated **core data structure implementations** into a functional **machine learning pipeline**.

Instead of relying on standard containers, key components such as **dynamic lists, hash tables, and heaps** are implemented from scratch and integrated into a neural network training workflow.

---

# Key Highlights

* Implemented multiple **core data structures from scratch**
* Built a **Multi-Layer Perceptron (MLP)** for machine learning tasks
* Implemented a **dataset pipeline and batching system**
* Integrated **xtensor** for high-performance tensor operations
* Designed reusable C++ components using **templates and iterators**

---

# System Overview

The framework consists of four major modules:

```
Dataset Pipeline
      │
      ▼
Custom Data Structures
(List / HashMap / Heap)
      │
      ▼
Tensor Computation Layer
      │
      ▼
Neural Network (MLP)
      │
      ▼
Training / Inference
```

Each component was designed to work together to simulate a simplified **machine learning workflow implemented entirely in C++**.

---

# Data Structures

The project includes several custom data structures implemented in C++ and used internally by the framework:

- **XArrayList** – dynamic array-based list with automatic resizing and iterator support  
- **DLinkedList** – doubly linked list for flexible sequential data operations  
- **XHashMap** – hash table with collision handling and dynamic resizing  
- **Heap** – priority queue implementation supporting efficient push/pop operations  

These structures provide foundational containers and demonstrate low-level algorithmic design.

---

# Dataset and DataLoader

To support machine learning workflows, the project includes a dataset management module inspired by modern ML frameworks.

Components include:

* **Dataset abstraction**
* **TensorDataset**
* **DataLoader**

Responsibilities:

* loading datasets
* batching samples
* iterating through training data
* preparing tensors for model input

This module simulates the data pipeline typically used in machine learning frameworks.

---

# Tensor Computation

The project uses **xtensor**, a C++ library for numerical tensor operations.

Capabilities include:

* multidimensional arrays
* vectorized mathematical operations
* efficient memory layout
* compatibility with NumPy-style computations

xtensor is used to implement neural network operations such as:

* matrix multiplication
* activation functions
* forward propagation

---

# Neural Network Implementation

The project implements a simplified **Multi-Layer Perceptron (MLP)** architecture.

Features include:

* configurable neural network layers
* forward propagation
* prediction and inference
* training utilities

The model operates on tensors and uses the dataset pipeline for feeding input batches.

This demonstrates how **machine learning algorithms can be implemented at a lower abstraction level in C++**.

---

# Project Structure

```
project-root
│
├── include
│   ├── list
│   │   ├── XArrayList
│   │   └── DLinkedList
│   │
│   ├── hash
│   │   └── XHashMap
│   │
│   ├── heap
│   │   └── Heap
│   │
│   ├── loader
│   │   ├── Dataset
│   │   └── DataLoader
│   │
│   ├── ann
│   │   └── Neural network components
│   │
│   └── tensor
│       └── xtensor utilities
│
├── src
│   ├── ann
│   ├── tensor
│   └── program.cpp
│
├── datasets
├── models
├── demo
│
├── config.txt
├── Makefile
└── compilation-command.sh
```

---

# Build Instructions

### Requirements

* C++17
* g++
* xtensor
* fmt

### Build using Make

```
make
```

### Manual compilation

```
./compilation-command.sh
```

---

# Running the Program

```
./program
```

Configuration parameters can be modified in:

```
config.txt
```

---

# Skills Demonstrated

This project demonstrates practical skills relevant to **Data Science and AI roles**, including:

* C++ system design
* template-based programming
* data structure implementation
* numerical computing
* machine learning fundamentals
* dataset and batching pipelines

---