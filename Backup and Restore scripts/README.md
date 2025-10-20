# 📦 Automated Backup and Restore System

## 🧭 Overview

This project automates directory backups and restoration using **Bash scripts** and a **Makefile**.  
It was developed as part of the *CC373 – Operating Systems* lab at Faculty Of Engineering Alexandria University Student AbdelRahman Elsayed with Id 3953

### 📂 Folder Structure :
---

-The project is in lab1 which contains :
 1-backupd.sh
 2-restore.sh
 3-backups
 4-source folder
 5-MakeFile
 6.readme.md


---

## ⚙️ Prerequisites  :
---

Before running the project, ensure you have:
- **Operating System:** Ubuntu / Linux-based environment  
- **Bash shell:** Version 4.0 or later  
- **Core utilities:** `cp`, `ls`, `cmp`, and `date` (preinstalled on Ubuntu)  
- **Make utility:**  
  Install if missing:
  ```bash
  sudo apt update
  sudo apt install make -y
---

## How to run the project step by step :
---

1-open the terminal 
2-write cd lab1 
3-then run MakeFile by typing make in the terminal 
4-now the backupd.sh should start working 
5-you can modify the source file by edit the text file of deleting any file from it.
6-running restore by typing make restore in the terminal and 3 options will show :
1-Restore to previous version
2-Restore to next version
3-Exit
7-don't forget to clean the backups by typing : make clean

---
