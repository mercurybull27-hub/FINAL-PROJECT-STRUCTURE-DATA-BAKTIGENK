# Distribusi Paket Kurir (Courier Package Distribution)

A C++ console application for a logistics company that assigns packages to couriers. It combines a **Multi Linked List (MLL-00)** for the courier-package relationship with a **Binary Search Tree (BST)** for tracking packages by tracking number (*resi*).

Final project for the **Struktur Data** (Data Structures) course, Topic 5.

## Features

**Core (MLL-00)**
- Add, delete, and search couriers (parent) and packages (child)
- Create, delete, and check courier-package relations (each package is carried by exactly one courier)
- Display couriers with their packages, and packages with their courier
- Count packages per courier and couriers per package

**Tracking (BST, key = tracking number)**
- In-order, pre-order, and post-order traversal
- Minimum, maximum, height, and node count

**Special functions**
- Track a package by tracking number, including the courier carrying it
- Update package status (`diproses`, `dikirim`, `diterima`); received packages are removed from the courier's list
- Reassign all packages from an unavailable courier to another courier in the same region
- Show the courier with the largest total package weight

**Suggested functions**
- Shipping cost estimate based on package weight
- Courier performance recap (packages delivered and currently carried)

## Data Structures

| Structure | Content |
|---|---|
| Parent (MLL) | Courier: ID, name, region |
| Child (MLL) | Package: tracking number, recipient, address, weight, status |
| BST | Package tracking, key = tracking number |

## Menu

```
+============================================+
|           DISTRIBUSI PAKET KURIR           |
+--------------------------------------------+
|  1. Data Kurir                             |
|  2. Data Paket                             |
|  3. Relasi Kurir - Paket                   |
|  4. Pelacakan Resi (BST)                   |
|  5. Fitur Khusus                           |
|  6. Fitur Saran                            |
|  0. Keluar                                 |
+============================================+
```

Each category opens a short submenu (at most 6 options).

## Project Structure

| File | Content |
|---|---|
| `kurir.h` | Structs and all function prototypes |
| `kurir.cpp` | Courier operations, menu helpers, main menu, Data Kurir / Fitur Khusus / Fitur Saran menus |
| `paket.cpp` | Package and relation operations, Data Paket / Relasi menus |
| `pelanggan.cpp` | BST operations and package tracking, BST menu |
| `main.cpp` | `int main()` only |

## Build and Run

Requires a C++11 compiler (g++).

```
g++ kurir.cpp paket.cpp pelanggan.cpp main.cpp -o kurir
./kurir
```

On Windows: `kurir.exe`.

## Team

- Rashya Iman Dehavilland
- Fazli Baktiadi
- Fathin Arib Nurhumam
