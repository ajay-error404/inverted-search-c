# 🔎 Inverted Search Engine (C Project)

## 📌 Overview
This project implements an Inverted Search Engine using C programming.  
It indexes words from multiple text files and allows efficient searching using a Hash Table with Linked Lists.

---

## 🧠 Concepts Used
- Hash Tables
- Linked Lists (Single & Nested)
- File Handling
- Dynamic Memory Allocation
- Structures and Enums
- Command Line Arguments

---

## 📂 Project Structure

- File List (Flist) – Stores input file names
- Main Node (M_node) – Stores unique words
- Sub Node (S_node) – Stores file name and word count
- Hash Table – Indexing based on first character

---

## ⚙️ Features
✔ Create Database  
✔ Display Database  
✔ Search Word  
✔ Save Database to File  
✔ Update Existing Database  

---

## 🛠 How to Compile

```bash
gcc src/*.c -Iinclude -o inverted_search
```

---

## ▶️ How to Run

```bash
./inverted_search file1.txt file2.txt
```

---

## 👨‍💻 Author
Ajay Krishna  
B.Tech ECE | Embedded Systems Aspirant
