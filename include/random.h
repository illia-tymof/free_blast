#ifndef RANDOM_H
#define RANDOM_H

#include <random>

class Random
{
public:
    Random()
    {
    }

    template <typename T>
    inline T get(T min, T max) const
    {
        return std::uniform_int_distribution<T>{min, max}(m_mt);
    }

    template <typename T>
    inline T getReal(T min, T max) const
    {
        return std::uniform_real_distribution<T>{min, max}(m_mt);
    }

    Random(const Random&) = delete;
    Random& operator=(const Random&) = delete;

private:
    mutable std::mt19937 m_mt {
        []
        {
            std::random_device rd {};
            std::seed_seq tmp { rd(), rd(), rd(), rd(),
                rd(), rd(), rd(), rd() };
            return std::mt19937 { tmp };
        }()
    };
};

#endif
