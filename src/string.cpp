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

String::String(char c) : String(1, c) {}

String::String(const String& other) : size_(other.size_), capacity_(size_), data_(new char[capacity_ + 1])
{
    std::memcpy(data_, other.data_, other.size_ + 1);
}

String::~String() { delete[] data_; }


// Capacity

size_t String::Size() const { return size_; }
size_t String::Length() const { return size_; }
size_t String::Capacity() const { return capacity_; }
bool String::Empty() const { return size_ == 0; }

void String::ShrinkToFit()
{
    if (capacity_ == size_)
    {
        return;
    }

    char* new_data = new char[size_ + 1];
    std::memcpy(new_data, data_, size_ + 1);

    delete[] data_;

    capacity_ = size_;

    data_ = new_data;
};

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
        (capacity_ == 0) ? new_capacity_ = 16 : new_capacity_ = capacity_ * 2;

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

void String::Clear()
{
    size_ = 0;
    data_[0] = '\0';
};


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

String operator+(const String& lhs, const String& rhs)
{
    String new_data = lhs;

    new_data += rhs;

    return new_data;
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

    return Length();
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

    return Length();
}


// Comparison operators

bool String::operator==(const String& other) const
{
    if (size_ != other.size_)
    {
        return false;
    }

    return std::memcmp(data_, other.data_, size_) == 0;
}

bool String::operator<(const String& other) const
{
    size_t min_size = std::min(size_, other.size_);

    int cmp = std::memcmp(data_, other.data_, min_size);

    if (cmp != 0)
    {
        return cmp < 0;
    }

    return size_ < other.size_;
}

bool String::operator>(const String& other) const { return other < *this; }

bool String::operator<=(const String& other) const { return !(*this > other); }

bool String::operator>=(const String& other) const { return !(*this < other); }


// Stream operators

std::ostream& operator<<(std::ostream& os, const String& str)
{
    for (size_t i = 0; i < str.Size(); ++i)
    {
        os << str[i];
    }

    return os;
}

std::istream& operator>>(std::istream& is, String& str)
{
    char c;
    is >> std::ws;

    if (!is || is.eof())
    {
        is.setstate(std::ios::failbit);
        return is;
    }

    str.Clear();

    while (is.get(c))
    {
        str.PushBack(c);

        int next = is.peek();

        if (next == ' ' || (next >= '\t' && next <= '\r') || next == std::char_traits<char>::eof())
        {
            break;
        }
    }
    return is;
}