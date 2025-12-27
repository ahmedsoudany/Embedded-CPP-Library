#pragma once
#include <array>
#include <cstddef> // For size_t
#include <cassert> // For debugging checks

template <typename T, size_t Capacity>
class StaticVector {
public:
    // Constructor
    StaticVector() : m_size(0) {
        // Correct Comment: Memory is allocated on the STACK or DATA segment.
        // No heap allocation occurs.
    }

    // 1. push_back
    // Returns true if successful, false if full (Safe, No Exceptions)
    bool push_back(const T& value) {
        if (m_size < Capacity) { // Use 'Capacity' (Template Param)
            m_data[m_size] = value;
            m_size++;
            return true;
        }
        return false; // Vector is full
    }

    // 2. pop_back
    void pop_back() {
        if (m_size > 0) {
            m_size--;
            // We don't need to "erase" the data. 
            // Decrementing the size effectively hides it.
        }
    }

    // 3. Accessors
    
    // Read-Write Access (for non-const objects)
    T& operator[](size_t index) {
        // Optional: In debug builds, check bounds
        // assert(index < m_size); 
        return m_data[index];
    }

    // Read-Only Access (for const objects) - CRITICAL for const correctness
    const T& operator[](size_t index) const {
        // assert(index < m_size);
        return m_data[index];
    }

    // 4. Capacity info
    size_t size() const { return m_size; }
    size_t capacity() const { return Capacity; }

    // Check if empty/full
    bool empty() const { return m_size == 0; }
    bool full() const { return m_size == Capacity; }

    // 5. Clear
    void clear() {
        m_size = 0; // Just reset the counter
    }

private:
    std::array<T, Capacity> m_data; // The storage
    size_t m_size;                  // The active element count
};