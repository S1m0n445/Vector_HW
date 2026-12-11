#pragma once

#include <cstddef>
#include <initializer_list>
#include <memory>
#include <new>
#include <stdexcept>
#include <utility>
#include <iostream>

template <typename T>
class Vector
{
private:
    std::allocator<T> alloc_;
    T* data_;
    std::size_t size_;
    std::size_t capacity_;

    T* data() noexcept { return data_; }
    const T* data() const noexcept { return data_; }

    void destroy_elements() noexcept
    {
        for (std::size_t i = size_; i > 0; --i)
        {
            std::allocator_traits<std::allocator<T>>::destroy(alloc_, data_ + i - 1);
        }
        size_ = 0;
    }

    void free_memory() noexcept
    {
        destroy_elements();
        if (data_)
        {
            std::allocator_traits<std::allocator<T>>::deallocate(alloc_, data_, capacity_);
            data_ = nullptr;
            capacity_ = 0;
        }
    }

public:
    Vector() noexcept
        : alloc_(), data_(nullptr), size_(0), capacity_(0) {}

    explicit Vector(std::size_t size, const T& value = T())
        : alloc_(), data_(nullptr), size_(0), capacity_(size)
    {
        if (capacity_ > 0)
        {
            data_ = std::allocator_traits<std::allocator<T>>::allocate(alloc_, capacity_);
        }
        try
        {
            for (; size_ < size; ++size_)
            {
                std::allocator_traits<std::allocator<T>>::construct(alloc_, data_ + size_, value);
            }
        }
        catch (...)
        {
            destroy_elements();
            std::allocator_traits<std::allocator<T>>::deallocate(alloc_, data_, capacity_);
            data_ = nullptr;
            capacity_ = 0;
            throw;
        }
    }

    Vector(std::initializer_list<T> list)
        : alloc_(), data_(nullptr), size_(0), capacity_(list.size())
    {
        if (capacity_ > 0)
        {
            data_ = std::allocator_traits<std::allocator<T>>::allocate(alloc_, capacity_);
        }
        try
        {
            for (const T& x : list)
            {
                std::allocator_traits<std::allocator<T>>::construct(alloc_, data_ + size_, x);
                ++size_;
            }
        }
        catch (...)
        {
            destroy_elements();
            std::allocator_traits<std::allocator<T>>::deallocate(alloc_, data_, capacity_);
            data_ = nullptr;
            capacity_ = 0;
            throw;
        }
    }

    Vector(const Vector& other)
        : alloc_(other.alloc_), data_(nullptr), size_(0), capacity_(other.size_)
    {
        if (capacity_ > 0)
        {
            data_ = std::allocator_traits<std::allocator<T>>::allocate(alloc_, capacity_);
        }
        try
        {
            for (; size_ < other.size_; ++size_)
            {
                std::allocator_traits<std::allocator<T>>::construct(alloc_, data_ + size_, other.data_[size_]);
            }
        }
        catch (...)
        {
            destroy_elements();
            std::allocator_traits<std::allocator<T>>::deallocate(alloc_, data_, capacity_);
            data_ = nullptr;
            capacity_ = 0;
            throw;
        }
    }

    Vector(Vector&& other) noexcept
        : alloc_(std::move(other.alloc_)),
          data_(other.data_),
          size_(other.size_),
          capacity_(other.capacity_)
    {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Vector& operator=(const Vector& other)
    {
        if (this != &other)
        {
            Vector tmp(other);
            swap(tmp);
        }
        return *this;
    }

    Vector& operator=(Vector&& other) noexcept
    {
        if (this != &other)
        {
            free_memory();
            alloc_ = std::move(other.alloc_);
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    ~Vector()
    {
        free_memory();
    }

    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }

    T& at(std::size_t index)
    {
        if (index >= size_)
            throw std::out_of_range("Vector::at: index >= size");
        return data_[index];
    }

    const T& at(std::size_t index) const
    {
        if (index >= size_)
            throw std::out_of_range("Vector::at: index >= size");
        return data_[index];
    }

    T& operator[](std::size_t index) { return data_[index]; }
    const T& operator[](std::size_t index) const { return data_[index]; }

    T get(std::size_t index) const
    {
        if (index >= size_)
            throw std::out_of_range("Vector::get: index >= size");
        return data_[index];
    }

    void set(std::size_t index, const T& value)
    {
        if (index >= size_)
            throw std::out_of_range("Vector::set: index >= size");
        data_[index] = value;
    }

    void reserve(std::size_t new_capacity)
    {
        if (new_capacity <= capacity_)
            return;

        T* new_data = std::allocator_traits<std::allocator<T>>::allocate(alloc_, new_capacity);
        std::size_t i = 0;
        try
        {
            for (; i < size_; ++i)
            {
                std::allocator_traits<std::allocator<T>>::construct(alloc_, new_data + i, std::move_if_noexcept(data_[i]));
            }
        }
        catch (...)
        {
            for (std::size_t j = i; j > 0; --j)
            {
                std::allocator_traits<std::allocator<T>>::destroy(alloc_, new_data + j - 1);
            }
            std::allocator_traits<std::allocator<T>>::deallocate(alloc_, new_data, new_capacity);
            throw;
        }

        destroy_elements();
        std::allocator_traits<std::allocator<T>>::deallocate(alloc_, data_, capacity_);
        data_ = new_data;
        capacity_ = new_capacity;
    }

    void resize(std::size_t new_size, T value = T())
    {
        if (new_size < size_)
        {
            for (std::size_t i = size_; i > new_size; --i)
            {
                std::allocator_traits<std::allocator<T>>::destroy(alloc_, data_ + i - 1);
            }
            size_ = new_size;
            return;
        }

        if (new_size > capacity_)
        {
            reserve(new_size);
        }

        const std::size_t old_size = size_;
        try
        {
            for (; size_ < new_size; ++size_)
            {
                std::allocator_traits<std::allocator<T>>::construct(alloc_, data_ + size_, value);
            }
        }
        catch (...)
        {
            for (std::size_t i = size_; i > old_size; --i)
            {
                std::allocator_traits<std::allocator<T>>::destroy(alloc_, data_ + i - 1);
            }
            size_ = old_size;
            throw;
        }
    }

    void push_back(const T& value)
    {
        if (size_ == capacity_)
        {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        std::allocator_traits<std::allocator<T>>::construct(alloc_, data_ + size_, value);
        ++size_;
    }

    void push_back(T&& value)
    {
        if (size_ == capacity_)
        {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        std::allocator_traits<std::allocator<T>>::construct(alloc_, data_ + size_, std::move(value));
        ++size_;
    }

    void pop_back()
    {
        if (size_ == 0)
            throw std::out_of_range("Vector::pop_back: empty vector");
        --size_;
        std::allocator_traits<std::allocator<T>>::destroy(alloc_, data_ + size_);
    }

    void clear() noexcept
    {
        destroy_elements();
    }

    void swap(Vector& other) noexcept
    {
        std::swap(alloc_, other.alloc_);
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    void print() const
    {
        for (std::size_t i = 0; i < size_; ++i)
        {
            std::cout << data_[i] << " ";
        }
        std::cout << "\n";
    }

    T* begin() noexcept { return data(); }
    T* end() noexcept { return data() + size_; }
    const T* begin() const noexcept { return data(); }
    const T* end() const noexcept { return data() + size_; }
};