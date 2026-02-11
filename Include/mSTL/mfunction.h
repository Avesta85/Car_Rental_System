#pragma once
#include <string>

namespace mf {
	template<typename T>
	T max(const T &ele1, const T &ele2) {
        return (ele1 > ele2) ? ele1 : ele2;
    }
    template<typename T>
    T& max(T &ele1, T &ele2) {
	    return (ele1 > ele2) ? ele1 : ele2;
	}

    template<typename T>
	T min(const T &ele1, const T &ele2) {
        return (ele1 < ele2) ? ele1 : ele2;
    }
    template<typename T>
    T& min( T &ele1,  T &ele2) {
	    return (ele1 < ele2) ? ele1 : ele2;
	}

    template<typename T>
    class less {
    public:
        less() = default;
        ~less() = default;

        bool operator ()(const T &ele1, const T &ele2) const {
            return ele1 < ele2;
        }
    };

    template<typename T>
    class greater {
    public:
        greater() = default;
        ~greater() = default;

        bool operator ()(const T &ele1, const T &ele2) const {
            return ele1 > ele2;
        }
    };

    template<typename T>
    class Hash {
    public:
        unsigned long long operator()(const T &elem_) const {
            return static_cast<unsigned long long>(elem_);
        }
    };

    template<>
    class Hash<int> {
    public:
        unsigned long long operator()(int x) const {
            unsigned long long v = static_cast<unsigned long long>(x);


            v += 0x9e3779b97f4a7c15ULL;
            v = (v ^ (v >> 30)) * 0xbf58476d1ce4e5b9ULL;
            v = (v ^ (v >> 27)) * 0x94d049bb133111ebULL;
            v = v ^ (v >> 31);

            return v;
        }
    };

    template<>
    class Hash<long long> {
    public:
        unsigned long long operator()(long long x) const {
            unsigned long long v = static_cast<unsigned long long>(x);

            v += 0x9e3779b97f4a7c15ULL;
            v = (v ^ (v >> 30)) * 0xbf58476d1ce4e5b9ULL;
            v = (v ^ (v >> 27)) * 0x94d049bb133111ebULL;
            v = v ^ (v >> 31);

            return v;
        }
    };


    template<>
    class Hash<std::string> {
    public:
        unsigned long long operator()(const std::string &str) const {
            unsigned long long hash = 1469598103934665603ULL;

            const unsigned long long prime = 1099511628211ULL;

            for (unsigned char c: str) {
                hash ^= c;
                hash *= prime;
            }
            hash ^= (hash >> 33);
            hash *= 0xff51afd7ed558ccdULL;
            hash ^= (hash >> 33);
            hash *= 0xc4ceb9fe1a85ec53ULL;
            hash ^= (hash >> 33);

            return hash;
        }
    };

    template<>
    class Hash<size_t> {
    public:
        unsigned long long operator()(size_t x) const {
            unsigned long long v = static_cast<unsigned long long>(x);

            v += 0x9e3779b97f4a7c15ULL;
            v = (v ^ (v >> 30)) * 0xbf58476d1ce4e5b9ULL;
            v = (v ^ (v >> 27)) * 0x94d049bb133111ebULL;
            v = v ^ (v >> 31);

            return v;
        }
    };
}
