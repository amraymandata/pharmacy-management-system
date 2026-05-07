# 💊 Pharmacy Management System

A complete **File-Based Pharmacy Management System** built using **C++** and advanced **File Organization** concepts including:

- Variable-Length Records
- Primary & Secondary Indexing
- CRUD Operations
- Space Reclamation (Avail List / First-Fit)
- Binary File Processing
- Object-Oriented Programming (OOP)

This project was developed as part of the **File Organization Course** and demonstrates efficient data storage and retrieval techniques using secondary storage.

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
Records are stored dynamically to minimize wasted space.

## 📌 Primary Index
Fast access using:

```cpp
map<int, int>
```

- Key → Record ID
- Value → File Offset

## 📌 Secondary Index
Search using names with:

```cpp
multimap<string, int>
```

Allows duplicate names and efficient searching.

## ♻️ Space Reclamation
Uses:
- Avail List
- First-Fit Allocation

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
- Indexing
- Avail List
- Space Reclamation
- OOP in C++
- Templates
- Maps & Multimaps
- Data Persistence

---

# 🚀 Technologies Used

- **C++**
- **STL (map / multimap)**
- **Binary File Handling**
- **Object-Oriented Programming**
- **File Organization Techniques**

---

# 📈 Performance

| Operation | Complexity |
|---|---|
| Search by ID | O(1) |
| Search by Name | O(log n) |
| Insert | O(n) |
| Delete by ID | O(1) |
| Display Top 5 | O(1) |

---

# ✨ Highlights

✅ Efficient File-Based Storage  
✅ Fast Searching using Indexing  
✅ Space Optimization using Avail List  
✅ Generic FileManager using Templates  
✅ Clean OOP Design  
✅ Fully Functional CRUD System  
✅ Supports Multiple Entities  

---

# 🎯 Conclusion

This project demonstrates how advanced **File Organization** techniques can be applied to build a real-world **Pharmacy Management System** with efficient storage, indexing, and retrieval mechanisms.

The system combines:
- **Data Structures**
- **Binary File Processing**
- **Indexing**
- **OOP Design**
- **Efficient Space Management**

into one complete practical application. 🚀
