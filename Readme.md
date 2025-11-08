# 🖥️ Assignment 3: System Monitor Tool (LSP)

## 📌 Objective

Develop a **System Monitor Tool** in **C++** that displays **real-time information** about system processes, memory usage, and CPU load — similar to the Linux `top` command.

---

## 🧩 Features

* Display **running processes** with details such as PID, CPU usage, memory usage, and status.
* Show **overall system statistics**:

  * CPU utilization
  * Memory usage
  * Load averages
* **Sort processes** based on CPU or memory usage.
* Allow **refreshing data in real-time** every few seconds.
* Optionally include **process termination (kill process)** feature.

---

## 🗓️ Day-wise Implementation Plan

### **Day 1**

* Design the basic **UI layout** (console-based).
* Gather system data using Linux **system calls** or files like `/proc/stat`, `/proc/meminfo`, `/proc/[pid]/status`.

### **Day 2**

* Display **process list** along with CPU and memory usage.

### **Day 3**

* Implement **sorting** of processes by CPU and memory usage.

### **Day 4**

* Add functionality to **kill processes**.

### **Day 5**

* Implement **real-time update** feature (refresh every few seconds).

---

## ⚙️ Technologies Used

* **Language:** C++
* **Operating System:** Linux
* **Libraries / APIs:**

  * `<iostream>`, `<fstream>`, `<sstream>` for I/O
  * `<dirent.h>` for directory access
  * `<unistd.h>` and `<sys/types.h>` for system-level operations
  * Linux `/proc` filesystem for fetching process and system data

---

## 🚀 How to Run

1. **Compile the code:**

   g++ -o system_monitor system_monitor.cpp

2. **Run the executable:**

   ./system_monitor

3. **(Optional)** Run with root privileges if monitoring restricted processes:

   sudo ./system_monitor

---

## 📁 File Structure

Assignment3/
│
├── system_monitor.cpp    # Main source file
├── README.md             # Documentation
└── Makefile              # (Optional) For easy compilation

---

## 👨‍💻 Author

**HIMANSHU PATRO**
**Course:** Linux System Programming (LSP)
**Assignment 3 – Capstone Project**

