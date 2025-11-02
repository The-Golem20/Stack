#ifndef __STACKARRAY_H__
#define __STACKARRAY_H__

#include <initializer_list>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <stdexcept>
#include <string>

namespace Stack {

    template <typename T>
    class TStackArray
    {
    private:
        T* pData;          
        int capacity;      
        int topIndex;      

    public:
        TStackArray(int initialCapacity = 10)
            : capacity(initialCapacity >= 0 ? initialCapacity : 10) 
            , topIndex(-1)
        {
            if (capacity == 0) {
                pData = nullptr; 
            }
            else {
                pData = new T[capacity];
            }
        }

        TStackArray(std::initializer_list<T> initList)
            : capacity(initList.size() > 0 ? initList.size() : 10)
            , topIndex(initList.size() - 1)
        {
            pData = new T[capacity];
            int i = 0;
            for (const T& item : initList)
            {
                pData[i++] = item;
            }
        }

        TStackArray(const TStackArray<T>& other)
            : capacity(other.capacity)
            , topIndex(other.topIndex)
        {
            pData = new T[capacity];
            for (int i = 0; i <= topIndex; ++i)
            {
                pData[i] = other.pData[i];
            }
        }

        TStackArray(TStackArray<T>&& other) noexcept
            : pData(other.pData)
            , capacity(other.capacity)
            , topIndex(other.topIndex)
        {
            other.pData = nullptr;
            other.capacity = 0;
            other.topIndex = -1;
        }

        ~TStackArray()
        {
            delete[] pData;
        }

        void Put(const T& element)
        {
            if (IsFull())
            {
                throw std::overflow_error("Stack is full");
            }
            pData[++topIndex] = element;
        }

        T Get()
        {
            if (IsEmpty())
            {
                throw std::underflow_error("Stack is empty");
            }
            return pData[topIndex--];
        }

        bool IsEmpty() const
        {
            return topIndex == -1;
        }

        bool IsFull() const
        {
            return topIndex == capacity - 1;
        }

        const T& Peek() const
        {
            if (IsEmpty())
            {
                throw std::underflow_error("Stack is empty");
            }
            return pData[topIndex];
        }

        T FindMin() const
        {
            if (IsEmpty())
            {
                throw std::underflow_error("Stack is empty");
            }

            T minElement = pData[0];
            for (int i = 1; i <= topIndex; ++i)
            {
                if (pData[i] < minElement)
                {
                    minElement = pData[i];
                }
            }
            return minElement;
        }

        void SaveToFile(const std::string& filename) const
        {
            std::ofstream file(filename);
            if (!file.is_open())
            {
                throw std::runtime_error("Cannot open file for writing");
            }

            file << topIndex + 1 << std::endl;
            for (int i = 0; i <= topIndex; ++i)
            {
                file << pData[i] << std::endl;
            }
        }

        void LoadFromFile(const std::string& filename)
        {
            std::ifstream file(filename);
            if (!file.is_open())
            {
                throw std::runtime_error("Cannot open file for reading");
            }

            int count;
            file >> count;

            if (count > capacity)
            {
                throw std::overflow_error("Stack capacity exceeded");
            }

            topIndex = -1;
            T element;
            for (int i = 0; i < count; ++i)
            {
                file >> element;
                pData[++topIndex] = element;
            }
        }

        TStackArray<T>& operator=(const TStackArray<T>& other)
        {
            if (this != &other)
            {
                delete[] pData;

                capacity = other.capacity;
                topIndex = other.topIndex;
                pData = new T[capacity];

                for (int i = 0; i <= topIndex; ++i)
                {
                    pData[i] = other.pData[i];
                }
            }
            return *this;
        }

        TStackArray<T>& operator=(TStackArray<T>&& other) noexcept
        {
            if (this != &other)
            {
                delete[] pData;

                pData = other.pData;
                capacity = other.capacity;
                topIndex = other.topIndex;

                other.pData = nullptr;
                other.capacity = 0;
                other.topIndex = -1;
            }
            return *this;
        }

        bool operator==(const TStackArray<T>& other) const
        {
            if (topIndex != other.topIndex)
            {
                return false;
            }

            for (int i = 0; i <= topIndex; ++i)
            {
                if (pData[i] != other.pData[i])
                {
                    return false;
                }
            }
            return true;
        }

        bool operator!=(const TStackArray<T>& other) const
        {
            return !(*this == other);
        }

        template <typename U>
        friend std::ostream& operator<<(std::ostream& os, const TStackArray<U>& stack);

        template <typename U>
        friend std::istream& operator>>(std::istream& is, TStackArray<U>& stack);
    };

    template <typename T>
    std::ostream& operator<<(std::ostream& os, const TStackArray<T>& stack)
    {
        os << "Stack[";
        for (int i = 0; i <= stack.topIndex; ++i)
        {
            os << stack.pData[i];
            if (i < stack.topIndex)
            {
                os << ", ";
            }
        }
        os << "]";
        return os;
    }

    template <typename T>
    std::istream& operator>>(std::istream& is, TStackArray<T>& stack)
    {
        int count;
        is >> count;

        stack.topIndex = -1;
        T element;
        for (int i = 0; i < count && !stack.IsFull(); ++i)
        {
            is >> element;
            stack.Put(element);
        }
        return is;
    }

} 

#endif 