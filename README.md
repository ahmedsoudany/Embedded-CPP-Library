# StaticVector: A Safe Embedded Container

## Overview
`StaticVector` is a C++17 template library designed for **safety-critical embedded systems** (Automotive/Aerospace). 

It mimics the API of `std::vector` but eliminates **dynamic memory allocation (Heap)**. All memory is allocated on the **Stack** (or static data segment) at compile-time, ensuring **deterministic behavior** and preventing memory fragmentation.

## Key Features
*   **Zero Heap Usage:** No `new`, `malloc`, or `std::allocator`.
*   **Deterministic:** No reallocations. Performance is O(1) for insertion.
*   **MISRA Compliant:** No exceptions are thrown. Errors (like full capacity) are handled via return codes (`bool`).
*   **Test Coverage:** Fully verified using **GoogleTest**.

## Usage
```cpp
#include "StaticVector.h"

// Create a vector with a maximum capacity of 20 integers
StaticVector<int, 20> sensor_data;

// Add data (returns false if full)
if (sensor_data.push_back(100)) {
    // Success
}

// Access data
size_t count = sensor_data.size();
int val = sensor_data[0];