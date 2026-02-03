#pragma once
#include "DoublyList.h"
#include "mVector.h"
typedef unsigned long long size_t;

template<typename KT , typename VT , typename HashFunction>
class HashMap {
public:
//create and delete
    HashMap(size_t init_size = 101 , float max_load_factor = 0.75);
    ~HashMap();
    HashMap(const HashMap& other);

// getter

    size_t size() const;
    bool empty() const;

    VT* find(const KT& key) const;

// upd

    void clear();
    void insert(const KT &key, const VT &value);
    bool erase(const KT& key);

//operator
    HashMap& operator=(const HashMap& other);


private:
    // class
    class Node {
        KT _key;
        VT _value;
        Node(KT key , VT value): _key(key), _value(value) {}
        bool operator==(const Node &other) const { return _key == other._key; }
    };
    // variable
    using Bucket = DoublyList<Node>;
    mVector<Bucket> _buckets;
    HashFunction _hashFunction;
    size_t _size;
    float _Max_Load_Factor;

    //helper function
    float load_factor() const;
    size_t get_bucket_index(const KT& key)  const;
    void rehash(size_t new_size);
    size_t next_size();
};

template<typename KT, typename VT, typename HashFunction>
HashMap<KT, VT, HashFunction>::HashMap(size_t init_size , float max_load_factor )
    : _buckets(init_size), _hashFunction(init_size) , _size(0) , _Max_Load_Factor(max_load_factor)
{
    ;
}

template<typename KT, typename VT, typename HashFunction>
HashMap<KT, VT, HashFunction>::~HashMap() {
    clear();
}

template<typename KT, typename VT, typename HashFunction>
HashMap<KT, VT, HashFunction>::HashMap(const HashMap &other)
    :_buckets(other._buckets), _hashFunction(other._hashFunction), _size(other._size)
        , _Max_Load_Factor(other._Max_Load_Factor)
{
    ;
}

template<typename KT, typename VT, typename HashFunction>
size_t HashMap<KT, VT, HashFunction>::size() const {
    return _size;
}

template<typename KT, typename VT, typename HashFunction>
bool HashMap<KT, VT, HashFunction>::empty() const {
    return _size == 0;
}

template<typename KT, typename VT, typename HashFunction>
VT * HashMap<KT, VT, HashFunction>::find(const KT &key) const {
    auto index = get_bucket_index(key);
    auto it = _buckets[index].find(Node(key , VT()));
    if (it != _buckets[index].end()) {
        return &(*it)._value;
    }
    return nullptr;
}

template<typename KT, typename VT, typename HashFunction>
void HashMap<KT, VT, HashFunction>::clear() {
    _size = 0;
    _buckets.clear();
}

template<typename KT, typename VT, typename HashFunction>
void HashMap<KT, VT, HashFunction>::insert(const KT &key, const VT &value) {
    auto hashed_key = get_hashed_key(key);
    auto && list = _buckets[hashed_key];
    auto it = list.find(Node(key , value));
    if (it != list.end()) {
        *(it)._value = value;
    }
    else {
        list.push_front(Node(key , value));
        _size++;
    }
    if (load_factor() > _Max_Load_Factor) {
        rehash(next_size());
    }
}

template<typename KT, typename VT, typename HashFunction>
bool HashMap<KT, VT, HashFunction>::erase(const KT &key) {
    auto index = get_bucket_index(key);
    auto it = _buckets[index].find(Node(key , VT()));
    if (it != _buckets[index].end()) {
        _buckets[index].erase(it);
        _size--;
        return true;
    }
    else {
        return false;
    }
}

template<typename KT, typename VT, typename HashFunction>
HashMap<KT, VT, HashFunction> & HashMap<KT, VT, HashFunction>::operator=(const HashMap &other) {
    if (other == *this) {
        return *this;
    }
    clear();
    _buckets = other._buckets;
    _hashFunction = other._hashFunction;
    _size = other._size;
    _Max_Load_Factor = other._Max_Load_Factor;
    return *this;

}

template<typename KT, typename VT, typename HashFunction>
size_t HashMap<KT, VT, HashFunction>::get_bucket_index(const KT &key) const {
    return _hashFunction(key) % _buckets.size();
}

template<typename KT, typename VT, typename HashFunction>
void HashMap<KT, VT, HashFunction>::rehash(size_t new_size) {
    mVector<Bucket> new_buckets(new_size);
    for (Bucket& bucket : _buckets) {
        for (node& node : bucket) {
            auto newHash = _hashFunction(node._key) % new_size;
            new_buckets[newHash] = node;
        }
    }
    _buckets = new_buckets;
}

template<typename KT, typename VT, typename HashFunction>
size_t HashMap<KT, VT, HashFunction>::next_size() {
    static size_t prime[24] = {
        193, 389, 769,
        1543, 3079, 6151, 12289, 24593,
        49157, 98317, 196613, 393241, 786433,
        1572869, 3145739, 6291469, 12582917,
        25165843, 50331653, 100663319,
        201326611, 402653189, 805306457,
        1610612741
    };
    static size_t count = 0;
    if (count++ < 24)
        return prime[count-1];

    for (size_t i = _buckets.size() * 2 ; i < _buckets.size() * 2.4; ++i) {
        bool flag = true;
        if (i % 2 == 0 or i % 3 == 0)
            continue;

        for (size_t j = 5; j * j <= i; j += 6)
        {
            if (i % j == 0 or i % (j + 2) == 0)
                flag = false;
                break;
        }

        if (flag)
            return i;
    }
    return size_t(_buckets.size() * 2.6) + 1;


}

template<typename KT, typename VT, typename HashFunction>
float HashMap<KT, VT, HashFunction>::load_factor() const {
    return (float)_size/ _buckets.size();
}

