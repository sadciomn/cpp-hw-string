#pragma once

#include <cstring>
#include <iostream>

class String
{
  private:
    size_t size_ = 0;
    size_t capacity_ = 0;
    char* data_ = nullptr;

  public:
    // Constructors and destructor

    String();
    String(const char* other);
    String(const size_t n, const char& c);
    String(char c); // For simple realization of addition (if 1st parameter is char, method gonna use this constructor)
    String(const String& other);
    ~String();


    // Assignment operator

    String& operator=(const String& other)
    {
        if (this == &other)
        {
            return *this;
        }

        if (this->capacity_ < other.capacity_)
        {
            size_ = other.size_;
            capacity_ = size_;

            delete[] data_;
            data_ = new char[other.capacity_ + 1];

            strcpy(data_, other.data_);

            return *this;
        }

        size_ = other.size_;
        std::strcpy(data_, other.data_);

        return *this;
    }


    // Capacity

    size_t Size() const;
    size_t Length() const;
    size_t Capacity() const;
    bool Empty() const;

    void ShrinkToFit();


    // Element access

    char& operator[](size_t index);
    const char& operator[](size_t index) const;

    char& Front();
    const char& Front() const;

    char& Back();
    const char& Back() const;

    char* Data();
    const char* Data() const;


    // Modifiers

    void PushBack(char c);
    void PopBack();
    void Clear();


    // Concatenation operators

    String& operator+=(const String& other);
    String& operator+=(char c);


    // Substring operations

    String Substr(size_t start, size_t count) const;
    size_t Find(const String& substring) const;
    size_t Rfind(const String& substring) const;


    // Comparison operators

    friend bool operator==(const String& lhs, const String& rhs);
    friend bool operator<(const String& lhs, const String& rhs);
};

String operator+(const String& lhs, const String& rhs);
String operator+(const String& lhs, char rhs);
String operator+(char lhs, const String& rhs);