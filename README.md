# 🏛️ ClassicStruct Visualizer

![C++](https://img.shields.io/badge/C++-17-blue.svg?style=flat-square&logo=c%2B%2B)
![Dear ImGui](https://img.shields.io/badge/UI-Dear_ImGui-red.svg?style=flat-square)
![CMake](https://img.shields.io/badge/Build-CMake-green.svg?style=flat-square&logo=cmake)
![Platform](https://img.shields.io/badge/Platform-Linux-lightgrey.svg?style=flat-square&logo=linux)

**ClassicStruct** is a high-performance, interactive educational tool built in C++ to visualize and explore core computer science data structures and algorithms in real-time.

Whether you're a student trying to grasp the mechanics of AVL tree rotations, or a developer brushing up on collision resolution in Hash Tables, ClassicStruct makes parsing and understanding these operations visual and intuitive.

## 🌟 Highlights
* **Pure C++ & ImGui:** Lightweight, blazing fast, and dependency-free core logic.
* **Interactive Step-by-Step:** Watch algorithms unfold in real-time with detailed execution logs.
* **Comprehensive Coverage:** From basic Linked Lists to self-balancing AVL Trees.
* **Professional UI:** A clean, distraction-free interface designed for learning.

## ℹ️ Overview

Understanding memory pointers and abstract data types can prove tedious when looking at terminal outputs. ClassicStruct bridges the gap between theoretical algorithms and visual memory. 

This project covers a complete university-level Data Structures curriculum:
* **Hash Tables:** Chaining & Open Addressing with live collision tracking.
* **Linked Lists:** Singly, Doubly, and Circular linked lists.
* **Stacks & Queues:** LIFO and FIFO visualizers with overflow/underflow protection.
* **Advanced Queues:** Priority Queues and Deques (Double-ended queues).
* **Trees:** Binary Search Trees (BST) and Self-Balancing AVL Trees with live Balance Factor (`B: x`) tracking.

---

## 🚀 Usage & Examples

ClassicStruct is entirely GUI-driven. Select a data structure from the left panel, input your values, and interact using the operation buttons. 

*(**Tip for the author:** Drag and drop your best GIFs or Screenshots here! People love seeing the UI in action before downloading.)*

### AVL Tree Auto-Balancing
Watch the tree perform Left/Right rotations automatically to maintain an optimal $O(\log n)$ height.
![AVL Tree Example](link_to_your_avl_screenshot.png)

### Hash Table Collision Resolution
Visualize how the Chaining method handles index collisions in real-time.
![Hash Table Example](link_to_your_hash_screenshot.png)

---

## ⬇️ Installation

Installing and building ClassicStruct is straightforward using CMake. 

**Prerequisites:** * `g++` or `clang` (C++17 support)
* `cmake` and `make`
* OpenGL 3 & GLFW3 (`sudo apt install libglfw3-dev` on Debian/Ubuntu)

```bash
# Clone the repository
git clone [https://github.com/YOUR_USERNAME/ClassicStruct-Visualizer.git](https://github.com/YOUR_USERNAME/ClassicStruct-Visualizer.git)
cd ClassicStruct-Visualizer

# Create a build directory
mkdir build && cd build

# Configure and compile
cmake ..
make

# Run the visualizer
./ClassicStruct
```

---

## 💭 Feedback & Contributing

I created this project to refine my understanding of C++ and complex data structures, and I hope it helps others do the same! 

* **Found a bug or have a suggestion?** Please open an [Issue](https://github.com/YOUR_USERNAME/ClassicStruct-Visualizer/issues).
* **Want to contribute?** Pull requests for new structures (like Graphs, Heaps, or Tries) or UI improvements are always welcome.

## 📄 License
This project is open-source and available under the MIT License.
