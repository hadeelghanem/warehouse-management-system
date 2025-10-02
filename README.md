# Warehouse Management System 

This repository contains my solution for **Assignment 1** of the Systems Programming course.  
The goal of the project was to build a **C++ simulation of a food warehouse** using **object-oriented programming** and the **Rule of Five**, focusing on memory safety and dynamic class design.

---

## Overview
- Implemented a **warehouse simulator** that manages customers, volunteers, and orders.  
- Supported multiple **customer types** (soldiers, civilians) and **volunteer types** (collectors, drivers, limited-role volunteers).  
- Designed an **order lifecycle**: pending → collecting → delivering → completed.  
- Added **commands/actions** for stepping simulation, placing orders, checking status, logging, backup/restore, and closing the warehouse.  

---

## Features
- **Object-Oriented Design** – abstract classes, inheritance, polymorphism.  
- **Rule of Five** – safe memory management with copy/move constructors and assignments.  
- **Simulation Engine** – time-step simulation with volunteer/customer interactions.  
- **Backup & Restore** – clone warehouse state and restore on demand.  
- **Memory Safety** – tested with **Valgrind** (no memory leaks).  

---

## Skills Gained
- Advanced **C++ OOP** design and abstractions.  
- Applying the **Rule of Five** for resource management.  
- Simulation-driven program design.  
- Debugging with **Valgrind** for memory safety.  

---

## ▶️ How to Run
Compile and run:
```bash
make
./bin/warehouse config.txt
