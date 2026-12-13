#ifndef DYNAMIC_ARRAY_SRC_ARRAY_IMPLEMENTATION_
#define DYNAMIC_ARRAY_SRC_ARRAY_IMPLEMENTATION_

#include "Array.h"

#include <iterator>
#include <utility>

template <typename T>
Array<T>::Array(const size_t capacity) : _size(0)
{
    _data = static_cast<T*>(malloc(capacity * sizeof(T)));
    _capacity = capacity;
}

template <typename T>
Array<T>::Array(const Array& other) : Array(other._capacity)
{
    for (size_t i = 0; i < other._size; ++i)
    {
        new (_data + i) T(other._data[i]);
        ++_size;
    }
}

template <typename T>
Array<T>& Array<T>::operator=(const Array& other)
{
    if (this == &other)
    {
        return *this;
    }

    Array copied(other);
    this->swap(copied);
    return *this;
}

template <typename T>
Array<T>::Array(Array&& other) noexcept
{
    this->swap(other);
}

template <typename T>
Array<T>& Array<T>::operator=(Array&& other) noexcept
{
    if (&other == this)
    {
        return *this;
    }

    clear();
    free(_data);
    _data = nullptr;
    _capacity = 0;

    this->swap(other);

    return *this;
}

template <typename T>
Array<T>::~Array()
{
    clear();
    free(_data);
}

template <typename T>
void Array<T>::swap(Array& other) noexcept
{
    std::swap(_data, other._data);
    std::swap(_size, other._size);
    std::swap(_capacity, other._capacity);
}

template <typename T>
const T& Array<T>::operator[](size_t index) const
{
    return _data[index];
}

template <typename T>
T& Array<T>::operator[](size_t index)
{
    return _data[index];
}

template <typename T>
size_t Array<T>::insert(const T& item)
{
    return insert(_size, item);
}

template <typename T>
size_t Array<T>::insert(size_t index, const T& item)
{
    T temp_value(item);

    if (_size == _capacity)
    {
        const size_t new_capacity = _capacity == 0
            ? default_capacity
            : static_cast<size_t>(std::ceil(_capacity * 2));
        copy_and_resize(new_capacity);
    }

    for (size_t i = _size; i != index; --i)
    {
        new (_data + i) T(std::move(_data[i - 1]));
        _data[i - 1].~T();
    }

    new (_data + index) T(std::move(temp_value));
    ++_size;

    return index;
}

template <typename T>
void Array<T>::remove(size_t index)
{
    _data[index].~T();

    for (size_t i = index; i + 1 < _size; ++i)
    {
        new (_data + i) T(std::move(_data[i + 1]));
        _data[i + 1].~T();
    }

    --_size;
}

template <typename T>
void Array<T>::clear()
{
    while(_size > 0)
    {
        _data[_size - 1].~T();
        --_size;
    }
}

template <typename T>
void Array<T>::copy_and_resize(const size_t new_capacity)
{
    T* new_buf = static_cast<T*>(malloc(new_capacity * sizeof(T)));

    const size_t min_size = std::min(_size, new_capacity);

    for (size_t i = 0; i < min_size; ++i)
    {
        new (new_buf + i) T(std::move(_data[i]));
    }

    clear();
    free(_data);

    _data = new_buf;
    _size = min_size;
    _capacity = new_capacity;
}

template <typename T>
Array<T>::Iterator::Iterator(
    Array* parent,
    const size_t index,
    const bool is_forward)
    : _parent(parent), _index(index), _is_forward(is_forward)
{
}

template <typename T>
T& Array<T>::Iterator::get()
{
    return _parent->_data[_index];
}

template <typename T>
void Array<T>::Iterator::set(const T& value)
{
    _parent->_data[_index] = value;
}

template <typename T>
void Array<T>::Iterator::next()
{
    if (!has_next())
    {
        return;
    }

    _index += _is_forward ? 1 : -1;
}

template <typename T>
bool Array<T>::Iterator::has_next() const
{
    return _is_forward
        ? _index < _parent->_size - 1
        : _index > 0;
}

template <typename T>
typename Array<T>::Iterator Array<T>::iterator()
{
    return Iterator(this, 0);
}

template <typename T>
typename Array<T>::Iterator Array<T>::reverse_iterator()
{
    return Iterator(this, _size - 1, false);
}

template <typename T>
Array<T>::ConstIterator::ConstIterator(
    const Array* parent,
    const size_t index,
    const bool is_forward)
    : _parent(parent), _index(index), _is_forward(is_forward)
{
}

template <typename T>
T& Array<T>::ConstIterator::get()
{
    return _parent->_data[_index];
}

template <typename T>
void Array<T>::ConstIterator::next()
{
    if (!has_next())
    {
        return;
    }

    _index += _is_forward ? 1 : -1;
}

template <typename T>
bool Array<T>::ConstIterator::has_next() const
{
    return _is_forward ? _index < _parent->_size - 1 : _index > 0;
}

template <typename T>
typename Array<T>::ConstIterator Array<T>::const_iterator()
{
    return ConstIterator(this, 0);
}

template <typename T>
typename Array<T>::ConstIterator Array<T>::reverse_const_iterator()
{
    return ConstIterator(this, _size-1, false);
}

#endif
