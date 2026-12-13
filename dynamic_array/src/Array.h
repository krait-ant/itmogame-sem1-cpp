#ifndef DYNAMIC_ARRAY_SRC_ARRAY_H_
#define DYNAMIC_ARRAY_SRC_ARRAY_H_

#include <new>

template <typename T>
class Array
{
    static constexpr size_t default_capacity = 8;

    T* _data;
    size_t _size;
    size_t _capacity;

    public:

        explicit Array(size_t capacity = default_capacity);
        Array(const Array& other);
        ~Array();
        Array& operator=(const Array& other);
        Array(Array&& other) noexcept;
        Array& operator=(Array&& other) noexcept;

        void swap(Array& other) noexcept;

        size_t size() const { return _size; }
        size_t capacity() const { return _capacity; }

        T& operator[](size_t index);
        const T& operator[](size_t index) const;

        size_t insert(const T& item);
        size_t insert(size_t index, const T& item);

        void remove(size_t index);
        void clear();
        void copy_and_resize(size_t new_capacity);

        class Iterator
        {
            Array* _parent;
            size_t _index;
            bool _is_forward;

            public:
                explicit Iterator(Array* parent, size_t index = 0, bool is_forward = true);

                T& get();
                void set(const T& value);

                void next();
                bool has_next() const;
        };

        Iterator iterator();
        Iterator reverse_iterator();

        class ConstIterator
        {
            const Array* _parent;
            size_t _index;
            bool _is_forward;

            public:
                explicit ConstIterator(const Array* parent, size_t index = 0, bool is_forward = true);

                T& get();

                void next();
                bool has_next() const;
        };

        ConstIterator const_iterator();
        ConstIterator reverse_const_iterator();
};

#include "Array.cpp"

#endif
