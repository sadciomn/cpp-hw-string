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
    String();
    String(const char* other);
    String(const size_t& n, const char& c);
    String(const String& other);
    ~String();

    size_t Size() const;
    size_t Length() const;
    size_t Capacity() const;

    char& operator[](size_t index);
    const char& operator[](size_t index) const;
    String& operator=(const String& other)
    {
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
    };

    void PushBack(char c);
    void PopBack();

    char& Front();
    char& Back();
    const char& Front() const;
    const char& Back() const;

    String& operator+=(const String& other);
    String& operator+=(char c);

    String operator+(const String& other) const;

    size_t Find(const String& substring) const;
    size_t Rfind(const String& substring) const;

    char* Data() const;
};