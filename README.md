# LL(1) Parser Generator

A C++ implementation of an **LL(1) grammar analyzer and parser**.  
This project builds the **FIRST** and **FOLLOW** sets of a context-free grammar, generates the **parsing table**, and verifies whether a given input string conforms to the grammar.

---

## ✨ Features
- Parses grammar from manual input  
- Automatically computes **FIRST** and **FOLLOW** sets  
- Detects **LL(1)** conflicts  
- Builds and displays the **parsing table**  
- Validates input strings against the grammar  

---



## 🧩 Example Grammar

S -> XYX  
X -> Y+ | -X | ~  
Y -> *X  

```~``` represents lambda (ε).


## ⚙️ Build & Run

``` make run ```


## 📂 Project Structure
.
├── include  
├── lib  
│   └── LL1.h  
├── Makefile  
├── output  
├── README.md  
└── src  
    ├── LL1.cpp  
    └── main.cpp  
