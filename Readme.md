# B+ Trees for Database  

## **B+ Tree Implementation for Databases using BF Library**  

This project implements a **B+ tree index structure** on top of a **Block File (BF) layer**.  
It supports record insertion, searching by key, and file management operations.  

---

## **Project Structure**

The project includes three main source files:  

### **1. `bp_datanode.c`**  
Defines the structure and operations for **data nodes** in the B+ tree.  
- Handles record storage in leaf nodes  
- Implements insertion logic for leaf splits  
- Provides helper functions for retrieving and printing records  

---

### **2. `bp_indexnode.c`**  
Defines the structure and operations for **index (internal) nodes** in the B+ tree.  
- Handles key insertion and node splitting in internal levels  
- Manages the linking of child pointers  
- Ensures tree balance after insertions  

---

### **3. `bp_file.c`**  
Manages the interaction with the **Block File (BF) layer**.  
- Implements file creation (`BP_CreateFile`) and opening (`BP_OpenFile`)  
- Provides file descriptor management  
- Handles reading/writing blocks and metadata  

---


### As of right now it doesn't support removal but I may revisit one day and create it ,along with a handmade BF.