#include "../string.hpp"
#include <algorithm>
#include <iostream>


// Constructors and destructor

String::String() : data_(new char[1]{'\0'}) {}

String::String(const char* other) : size_(std::strlen(other)), capacity_(size_), data_(new char[capacity_ + 1])
{
    std::strcpy(data_, other);
}

String::String(const size_t& n, const char& c) : size_(n), capacity_(n), data_(new char[capacity_ + 1])
{
    std::fill(data_, data_ + size_, c);
    data_[size_] = '\0';
}

String::String(const String& other) : size_(other.size_), capacity_(size_), data_(new char[capacity_ + 1])
{
    std::memcpy(data_, other.data_, other.size_ + 1);
}

String::~String() { delete[] data_; }


// Capacity

size_t String::Size() const { return size_; }
size_t String::Length() const { return size_; }
size_t String::Capacity() const { return capacity_; }
bool String::Empty() { return size_ == 0; }


// Element access

char& String::operator[](size_t index) { return data_[index]; }
const char& String::operator[](size_t index) const { return data_[index]; }

char& String::Front() { return data_[0]; }
const char& String::Front() const { return data_[0]; }

char& String::Back() { return data_[size_ - 1]; }
const char& String::Back() const { return data_[size_ - 1]; }

char* String::Data() { return data_; }
const char* String::Data() const { return data_; }


// Modifiers

void String::PushBack(char c)
{
    if (capacity_ > size_)
    {
        data_[size_] = c;
        data_[size_ + 1] = '\0';
        ++size_;
    }
    else
    {
        size_t new_capacity_;
        (capacity_ == 0) ? new_capacity_ = 16 : new_capacity_ *= 2;

        char* tmp_data = new char[new_capacity_ + 1];
        capacity_ = new_capacity_;

        std::memcpy(tmp_data, data_, size_ + 1);
        delete[] data_;

        tmp_data[size_] = c;
        tmp_data[size_ + 1] = '\0';

        data_ = tmp_data;
        ++size_;
    }
}

void String::PopBack()
{
    data_[size_ - 1] = '\0';
    --size_;
}


// Concatenation operators

String& String::operator+=(const String& other)
{
    // If capacity allows to put some letters, than we put letters without "new"
    if (capacity_ - size_ >= other.size_)
    {
        std::memcpy(data_ + size_, other.data_, other.size_);

        size_ += other.size_;
        data_[size_] = '\0';

        return *this;
    }

    size_t new_capacity_ = std::max(capacity_ * 2, size_ + other.size_);
    char* tmp_data = new char[new_capacity_ + 1];
    capacity_ = new_capacity_;

    std::memcpy(tmp_data, data_, size_ + 1);
    std::memcpy(tmp_data + size_, other.data_, other.size_);

    delete[] data_;

    size_ += other.size_;
    tmp_data[size_] = '\0';
    data_ = tmp_data;

    return *this;
}

String& String::operator+=(char c)
{
    PushBack(c);
    return *this;
}

String String::operator+(const String& other) const
{
    String tmp_data = *this;
    tmp_data += other;

    return tmp_data;
}


// Substring operations

size_t String::Find(const String& substring) const
{
    if (size_ < substring.size_)
    {
        return Length();
    }

    for (size_t i = 0; i < size_ - substring.size_ + 1; ++i)
    {
        if (std::memcmp(data_ + i, substring.data_, substring.size_) == 0)
        {
            return i;
        }
    }
}

size_t String::Rfind(const String& substring) const
{
    if (size_ < substring.size_)
    {
        return Length();
    }

    // Use i - 1 to avoid unsigned integer overflow
    for (size_t i = size_ - substring.size_ + 1; i > 0; --i)
    {
        if (std::memcmp(data_ + (i - 1), substring.data_, substring.size_) == 0)
        {
            return i - 1;
        }
    }
}


// Stream operators

std::ostream& operator<<(std::ostream& os, const String& str)
{
    for (size_t i = 0; i < str.Size(); ++i)
    {
        os << str[i];
    }

    return os;
}