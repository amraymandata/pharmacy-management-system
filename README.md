# 💊 Pharmacy Management System

A complete **File-Based Pharmacy Management System** built using **C++** and advanced **File Organization** concepts including:

- Variable-Length Records
- Primary & Secondary Indexing
- Binary Search
- CRUD Operations
- Space Reclamation (Avail List / First-Fit)
- Binary File Processing
- Object-Oriented Programming (OOP)

This project was developed as part of the **File Organization Course** and demonstrates efficient data storage and retrieval techniques using secondary storage.  
The system focuses on implementing low-level file handling concepts manually without relying on databases.

---

# 👨‍💻 Team Members

- **Amr Ayman**
- **Amr Khaled**
- **Fares Ragaa**
- **Ziad Gomaa**
- **Ahmed Khaled**

---

# 📌 Project Features

## ✅ Entities Implemented

### 💊 Medicine
- Medicine ID
- Medicine Name
- Category
- Price
- Quantity
- Expiry Date

### 👤 Customer
- Customer ID
- Customer Name
- Phone
- Address
- Balance

### 🧾 Sales
- Sale ID
- Medicine ID
- Medicine Name
- Customer Name
- Quantity
- Unit Price
- Total Price
- Sale Date

---

# ⚡ Core Functionalities

## 🔹 CRUD Operations

### ➕ Create
- Add new records
- Reuse deleted spaces using First-Fit strategy

### 🔍 Read
- Search by ID
- Search by Name
- Display All Records
- Display Top 5 Records

### ✏️ Update
- Update by ID
- Update by Name

### ❌ Delete
- Delete by ID
- Delete by Name
- Mark deleted records using deletion flags

---

# 🗂 File Organization Concepts Used

## 📁 Variable-Length Records
Records are stored dynamically to reduce wasted storage space.

## 📌 Primary Index
Implemented using:

```cpp
vector<pair<int, int>>
```

- First Value → Record ID
- Second Value → File Offset

The primary index is sorted by ID and searched using **Binary Search** for fast direct access.

---

## 📌 Secondary Index
Implemented using:

```cpp
vector<pair<string, int>>
```

- First Value → Record Name
- Second Value → Record ID

The secondary index is sorted alphabetically and searched using **Binary Search**.

---

## 🔎 Binary Search
Efficient searching is achieved using Binary Search on sorted index vectors.

This significantly improves search performance compared to sequential access.

---

## ♻️ Space Reclamation
Uses:
- Avail List
- First-Fit Allocation Strategy

Deleted records are reused efficiently instead of wasting file space.

---

# 🏗 System Architecture

```text
Pharmacy Management System
│
├── Medicine Management
│   ├── Add Medicine
│   ├── Search Medicine
│   ├── Update Medicine
│   ├── Delete Medicine
│   └── Display Medicines
│
├── Customer Management
│   ├── Add Customer
│   ├── Search Customer
│   ├── Update Customer
│   ├── Delete Customer
│   └── Display Customers
│
└── Sales Management
    ├── Make Sale
    ├── View Sales
    └── Update Stock
```

---

# 📂 Project Structure

```text
pharmacy-management-system/
│
├── include/
│   ├── fileManager.h
│   ├── database.h
│   ├── index.h
│   └── pharmacySystem.h
│
├── src/
│   ├── database/
│   ├── fileManager/
│   └── indexing/
│
├── data/
│   ├── medicine.dat
│   ├── customer.dat
│   └── sales.dat
│
└── main.cpp
```

---

# 🧠 Concepts Covered

- File Processing
- Binary Files
- Seeking & Offsets
- Variable-Length Records
- Primary & Secondary Indexing
- Binary Search
- Avail List
- Space Reclamation
- OOP in C++
- Templates
- STL Vectors & Pairs
- Data Persistence

---

# 🚀 Technologies Used

- **C++**
- **STL (`vector`, `pair`)**
- **Binary File Handling**
- **Object-Oriented Programming**
- **File Organization Techniques**

---

# 📈 Performance

| Operation | Complexity |
|---|---|
| Search by ID | O(log n) |
| Search by Name | O(log n) |
| Insert | O(n) |
| Delete | O(n) |
| Direct File Access | O(1) |

---

# ✨ Highlights

✅ Efficient File-Based Storage  
✅ Fast Searching using Binary Search  
✅ Space Optimization using Avail List  
✅ Generic FileManager using Templates  
✅ Clean OOP Design  
✅ Fully Functional CRUD System  
✅ Supports Multiple Entities  
✅ Manual Index Management  

---

# 🎯 Conclusion

This project demonstrates how advanced **File Organization** concepts can be applied to build a real-world **Pharmacy Management System** using pure **C++** and low-level file processing techniques.

The system combines:

- **Binary File Processing**
- **Indexing**
- **Binary Search**
- **Efficient Space Management**
- **Object-Oriented Design**

into one complete practical application focused on efficient secondary storage management. 🚀
