#include "BitArray.h"
#include <stdexcept>

BitArray::BitArray() : data_(nullptr), size_(0), capacity_(0) {
}

BitArray::~BitArray() {
    delete[] data_;
}

BitArray::BitArray(int num_bits, unsigned long value)
    : data_(nullptr), size_(0), capacity_(0) {
    if (num_bits < 0) {
        throw std::invalid_argument("negative size");
    }
    int words = wordCount(num_bits);
    if (words > 0) {
        data_ = new unsigned long[words]();
        capacity_ = words;
        size_ = num_bits;
        data_[0] = value;
        trim();
    }
}

BitArray::BitArray(const BitArray& b) //конструктор копирования
    : data_(nullptr), size_(0), capacity_(0) {
    int words = wordCount(b.size_);
    if (words > 0) {
        data_ = new unsigned long[words];
        capacity_ = words;
        size_ = b.size_;
        for (int i = 0; i < words; i++) {
            data_[i] = b.data_[i];
        }
    }
}

void BitArray::swap(BitArray& b) {
    unsigned long* tmp_data = data_;
    data_ = b.data_;
    b.data_ = tmp_data;

    int tmp_size = size_;
    size_ = b.size_;
    b.size_ = tmp_size;

    int tmp_capacity = capacity_;
    capacity_ = b.capacity_;
    b.capacity_ = tmp_capacity;
}

BitArray& BitArray::operator=(const BitArray& b) { // присваивание: временная копия, меняем себя с ней местами
    BitArray tmp(b);
    swap(tmp);
    return *this;
}

int BitArray::wordCount(int num_bits) { //сколько слов надо
    return num_bits / BITS + (num_bits % BITS != 0 ? 1 : 0);
}

void BitArray::trim() { //обнуление лишних битов в последнем слове
    int rest = size_ % BITS;
    if (rest != 0) {
        data_[size_ / BITS] &= (1UL << rest) - 1;
    }
}

void BitArray::reserveWords(int words) { //увеличиваем буфер минимум до words слов
    if (words <= capacity_) {
        return;
    }
    unsigned long* new_data = new unsigned long[words]();
    int used = wordCount(size_);
    for (int i = 0; i < used; i++) {
        new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = words;
}

bool BitArray::getBit(int i) const { //читаем бит без проверки (слово позиция)
    return ((data_[i / BITS] >> (i % BITS)) & 1UL) != 0;
}

void BitArray::setBit(int i, bool val) { //записываем бит без проверки
    unsigned long mask = 1UL << (i % BITS);
    if (val) {
        data_[i / BITS] |= mask;
    } else {
        data_[i / BITS] &= ~mask;
    }
}

void BitArray::checkIndex(int i) const { //проверка индекса
    if (i < 0 || i >= size_) {
        throw std::out_of_range("bit index out of range");
    }
}

void BitArray::checkSize(const BitArray& b) const { //проверка размеров
    if (size_ != b.size_) {
        throw std::invalid_argument("arrays have different sizes");
    }
}

void BitArray::resize(int num_bits, bool value) {
    if (num_bits < 0) {
        throw std::invalid_argument("negative size");
    }
    int old_size = size_;
    if (num_bits < old_size) { // 1. массив уменьшается (слова вне размера обнуляем)
        int new_words = wordCount(num_bits);
        int old_words = wordCount(old_size);
        for (int i = new_words; i < old_words; i++) {
            data_[i] = 0;
        }
        size_ = num_bits;
        trim();
        return;
    }
    reserveWords(wordCount(num_bits)); // 2. массив растет или не меняется (уведичиваем буфер при необ)
    size_ = num_bits;
    if (value) {
        for (int i = old_size; i < num_bits; i++) {
            setBit(i, true);
        }
    }
}

void BitArray::clear() { // освобождаем память
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}

void BitArray::push_back(bool bit) { //добавляем бит в конец
    if (wordCount(size_ + 1) > capacity_) {
        int new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
        reserveWords(new_capacity);
    }
    size_++;
    if (bit) {
        setBit(size_ - 1, true);
    }
}

//побитовые операции
BitArray& BitArray::operator&=(const BitArray& b) {
    checkSize(b);
    int words = wordCount(size_);
    for (int i = 0; i < words; i++) {
        data_[i] &= b.data_[i];
    }
    return *this;
}

BitArray& BitArray::operator|=(const BitArray& b) {
    checkSize(b);
    int words = wordCount(size_);
    for (int i = 0; i < words; i++) {
        data_[i] |= b.data_[i];
    }
    return *this;
}

BitArray& BitArray::operator^=(const BitArray& b) {
    checkSize(b);
    int words = wordCount(size_);
    for (int i = 0; i < words; i++) {
        data_[i] ^= b.data_[i];
    }
    return *this;
}

//сдвиги
BitArray BitArray::operator<<(int n) const {
    if (n < 0) {
        throw std::invalid_argument("negative shift");
    }
    BitArray result(size_);
    if (n >= size_) {
        return result;
    }
    int words = wordCount(size_);
    int wordShift = n / BITS; //колво слов сдвига
    int bitShift = n % BITS; //колво битов сдвига внутри слова
    for (int i = words - 1; i >= wordShift; i--) {
        unsigned long w = data_[i - wordShift] << bitShift;
        if (bitShift > 0 && i - wordShift >= 1) {
            w |= data_[i - wordShift - 1] >> (BITS - bitShift);
        }
        result.data_[i] = w;
    }
    result.trim();
    return result;
}

BitArray BitArray::operator>>(int n) const {
    if (n < 0) {
        throw std::invalid_argument("negative shift");
    }
    BitArray result(size_);
    if (n >= size_) {
        return result;
    }
    int words = wordCount(size_);
    int wordShift = n / BITS;
    int bitShift = n % BITS;
    for (int i = 0; i + wordShift < words; i++) {
        unsigned long w = data_[i + wordShift] >> bitShift;
        if (bitShift > 0 && i + wordShift + 1 < words) {
            w |= data_[i + wordShift + 1] << (BITS - bitShift);
        }
        result.data_[i] = w;
    }
    return result;
}
//массив меняется
BitArray& BitArray::operator<<=(int n) {
    *this = *this << n;
    return *this;
}

BitArray& BitArray::operator>>=(int n) {
    *this = *this >> n;
    return *this;
}

BitArray& BitArray::set(int n, bool val) { //установить n в val
    checkIndex(n);
    setBit(n, val);
    return *this;
}

BitArray& BitArray::set() { //установить все биты в true
    int words = wordCount(size_);
    for (int i = 0; i < words; i++) {
        data_[i] = ~0UL;
    }
    trim();
    return *this;
}

BitArray& BitArray::reset(int n) { // сброс n в false
    return set(n, false);
}

BitArray& BitArray::reset() { // тут все
    int words = wordCount(size_);
    for (int i = 0; i < words; i++) {
        data_[i] = 0;
    }
    return *this;
}

bool BitArray::any() const { //наличие хотя бы одной единицы
    int words = wordCount(size_);
    for (int i = 0; i < words; i++) {
        if (data_[i] != 0) {
            return true;
        }
    }
    return false;
}

bool BitArray::none() const { //отсутствие единиц
    return !any();
}

BitArray BitArray::operator~() const { //инверсия, возвращаем копию
    BitArray result(*this);
    int words = wordCount(size_);
    for (int i = 0; i < words; i++) {
        result.data_[i] = ~result.data_[i];
    }
    result.trim();
    return result;
}

int BitArray::count() const { //подсчет единичных бит
    int result = 0;
    int words = wordCount(size_);
    for (int i = 0; i < words; i++) {
        unsigned long w = data_[i];
        while (w != 0) {
            w &= w - 1;
            result++;
        }
    }
    return result;
}

BitArray::reference BitArray::operator[](int i) { //конст, возврщ посредника, через которого можно писать
    checkIndex(i);
    return reference(*this, i);
}

bool BitArray::operator[](int i) const { //не конст, только чтение значения бита
    checkIndex(i);
    return getBit(i);
}

int BitArray::size() const {
    return size_;
}

bool BitArray::empty() const {
    return size_ == 0;
}

std::string BitArray::to_string() const { //строка из 0 и 1
    std::string result;
    result.reserve(size_);
    for (int i = 0; i < size_; i++) {
        result += getBit(i) ? '1' : '0';
    }
    return result;
}

bool operator==(const BitArray& a, const BitArray& b) { //равенство
    if (a.size_ != b.size_) {
        return false;
    }
    int words = BitArray::wordCount(a.size_);
    for (int i = 0; i < words; i++) {
        if (a.data_[i] != b.data_[i]) {
            return false;
        }
    }
    return true;
}

bool operator!=(const BitArray& a, const BitArray& b) {
    return !(a == b);
}

//бинарные & | ^
BitArray operator&(const BitArray& b1, const BitArray& b2) {
    BitArray result(b1);
    result &= b2;
    return result;
}

BitArray operator|(const BitArray& b1, const BitArray& b2) {
    BitArray result(b1);
    result |= b2;
    return result;
}

BitArray operator^(const BitArray& b1, const BitArray& b2) {
    BitArray result(b1);
    result ^= b2;
    return result;
}

BitArray::reference::reference(BitArray& arr, int index) // конструктор, с каким индексом и массивом работаем
    : arr_(arr), index_(index) {
}

BitArray::reference& BitArray::reference::operator=(bool x) { //записываем значение в бит
    arr_.set(index_, x);
    return *this;
}

BitArray::reference& BitArray::reference::operator=(const reference& x) { //читаем значение х и записываемв наш бит
    arr_.set(index_, static_cast<bool>(x));
    return *this;
}

BitArray::reference::operator bool() const { //читаем бит
    return static_cast<const BitArray&>(arr_)[index_];
}

BitArray::reference& BitArray::reference::flip() { //читаем и записываем обратное значение
    arr_.set(index_, !static_cast<bool>(*this));
    return *this;
}
