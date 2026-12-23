#ifndef BITARRAY_H
#define BITARRAY_H

#include <string>

/**
 * Dynamically sized bit array.
 * Bits are packed into words (unsigned long) stored in a manually allocated buffer.
 * Bit 0 is the least significant one (the lowest bit of the initial value).
 * to_string() prints bit 0 first, i.e. the lowest index is the leftmost character.
 * Invalid index -> std::out_of_range.
 * Negative size, negative shift or operands of different sizes -> std::invalid_argument.
 * If memory cannot be allocated, std::bad_alloc is thrown and the array is left unchanged.
 */
class BitArray {
public:
    /**
     * Proxy object returned by non-const operator[].
     * Makes it possible to write arr[i] = value and to read arr[i] as bool.
     */
    class reference {
    public:
        /// Writes x into the referenced bit.
        reference& operator=(bool x);
        /// Copies the value of the bit referenced by x into the referenced bit.
        reference& operator=(const reference& x);
        /// Reads the referenced bit.
        operator bool() const;
        /// Inverts the referenced bit.
        reference& flip();

    private:
        friend class BitArray;
        reference(BitArray& arr, int index);

        BitArray& arr_;
        int index_;
    };

    /// Creates an empty array (size 0). No memory is allocated.
    BitArray();
    /// Releases the memory.
    ~BitArray();

    /**
     * Creates an array of num_bits bits. The lowest bits are taken from value;
     * bits of value beyond num_bits are discarded, the rest are zeros.
     * throws std::invalid_argument if num_bits < 0
     */
    explicit BitArray(int num_bits, unsigned long value = 0);
    /// Creates a deep copy of b (allocates its own buffer).
    BitArray(const BitArray& b);

    /// Swaps contents with b. Never throws.
    void swap(BitArray& b);
    /// Deep copy assignment. Safe for self-assignment.
    BitArray& operator=(const BitArray& b);

    /**
     * Changes the size. Existing bits are kept (up to the new size),
     * new bits are set to value.
     * throws std::invalid_argument if num_bits < 0
     */
    void resize(int num_bits, bool value = false);
    /// Makes the array empty (size 0) and releases the memory.
    void clear();
    /// Appends one bit to the end; size grows by 1.
    /// The buffer capacity is doubled when it is full, so the amortized cost is O(1).
    void push_back(bool bit);

    /**
     * Bitwise AND / OR / XOR with b, in place.
     * throws std::invalid_argument if sizes differ
     *         (the operation is defined only for equal sizes)
     */
    BitArray& operator&=(const BitArray& b);
    BitArray& operator|=(const BitArray& b);
    BitArray& operator^=(const BitArray& b);

    /**
     * Shifts bits by n positions (<< towards higher indexes, >> towards lower),
     * vacated bits are filled with zeros, size does not change.
     * If n >= size() the result is all zeros.
     * Note: since bit 0 is printed first, << moves bits to the right in to_string().
     * throws std::invalid_argument if n < 0
     */
    BitArray& operator<<=(int n);
    BitArray& operator>>=(int n);
    /// Same as above, but returns a new array and leaves *this unchanged.
    BitArray operator<<(int n) const;
    BitArray operator>>(int n) const;

    /**
     * Sets bit n to val.
     * throws std::out_of_range if n < 0 or n >= size()
     */
    BitArray& set(int n, bool val = true);
    /// Sets all bits to true.
    BitArray& set();

    /**
     * Sets bit n to false.
     * throws std::out_of_range if n < 0 or n >= size()
     */
    BitArray& reset(int n);
    /// Sets all bits to false.
    BitArray& reset();

    /// True if at least one bit is set (false for an empty array).
    bool any() const;
    /// True if no bit is set (also true for an empty array).
    bool none() const;
    /// Returns a bitwise inverted copy. Size does not change.
    BitArray operator~() const;
    /// Number of set bits.
    int count() const;

    /**
     * Access to the bit with index i.
     * The non-const version returns a proxy that can be assigned to.
     * throws std::out_of_range if i < 0 or i >= size()
     */
    reference operator[](int i);
    /// Returns the value of the bit with index i.
    /// throws std::out_of_range if i < 0 or i >= size()
    bool operator[](int i) const;

    /// Number of bits in the array.
    int size() const;
    /// True if the size is 0.
    bool empty() const;
    /// String of '0' and '1' characters, one per bit, starting from bit 0.
    std::string to_string() const;

    /// True if sizes are equal and all bits are equal.
    friend bool operator==(const BitArray& a, const BitArray& b);

private:
    // Number of bits in one word.
    static const int BITS = sizeof(unsigned long) * 8;

    unsigned long* data_;   // buffer of words; nullptr if nothing is allocated
    int size_;              // number of bits in the array
    int capacity_;          // number of words allocated in data_

    // Invariant: every bit of the buffer with index >= size_ is 0.
    static int wordCount(int num_bits);  // words needed to hold num_bits bits
    void trim();                         // zero the unused bits of the last used word
    void reserveWords(int words);        // grow the buffer to at least the given number of words
    bool getBit(int i) const;            // read with no index checks
    void setBit(int i, bool val);        // write with no index checks
    void checkIndex(int i) const;        // invalid index -> std::out_of_range
    void checkSize(const BitArray& b) const;  // different sizes -> std::invalid_argument
};

/// Negation of operator==.
bool operator!=(const BitArray& a, const BitArray& b);

/// Bitwise AND / OR / XOR returning a new array.
/// throws std::invalid_argument if sizes differ
BitArray operator&(const BitArray& b1, const BitArray& b2);
BitArray operator|(const BitArray& b1, const BitArray& b2);
BitArray operator^(const BitArray& b1, const BitArray& b2);

#endif
