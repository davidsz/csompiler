#pragma once

#include <array>
#include <cstddef>
#include <stdexcept>

template <typename T, std::size_t N>
class CircularBuffer {
public:
    const T &at(std::size_t index) const {
        if (index >= m_size)
            throw std::out_of_range("index out of range");
        return m_data[(m_head + index) % N];
    }

    void push(const T &value) {
        m_data[(m_head + m_size) % N] = value;
        if (m_size < N)
            ++m_size;
        else
            m_head = (m_head + 1) % N;
    }

    T pop() {
        if (empty())
            throw std::out_of_range("buffer is empty");
        T value = m_data[m_head];
        m_head = (m_head + 1) % N;
        --m_size;
        return value;
    }

    const T &front() const {
        if (empty())
            throw std::out_of_range("buffer is empty");
        return m_data[m_head];
    }

    const T &tail() const {
        if (empty())
            throw std::out_of_range("buffer is empty");
        return m_data[(m_head + m_size - 1) % N];
    }

    bool empty() const { return m_size == 0; }
    bool full() const { return m_size == N; }
    std::size_t size() const { return m_size; }
    static constexpr std::size_t capacity() { return N; }

private:
    std::array<T, N> m_data{};
    std::size_t m_head = 0;
    std::size_t m_size = 0;
};
