#pragma once
#include <cstddef>
#include "DoublyList.h"
#include "mfunction.h"
#include "mVector.h"

template<typename KT , typename VT , typename HashFunction = mf::Hash<KT>>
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
    public:
        KT _key;
        VT _value;
        Node() : _key(), _value() {}
        Node(const KT& key, const VT& value): _key(key), _value(value) {}
        bool operator==(const Node &other) const { return _key == other._key; }
        bool operator!=(const Node &other) const { return !(*this == other); }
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
};

template<typename KT, typename VT, typename HashFunction>
HashMap<KT, VT, HashFunction>::HashMap(size_t init_size , float max_load_factor )
    : _hashFunction(), _size(0) , _Max_Load_Factor(max_load_factor)
{
    _buckets.resize(init_size);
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
    for (size_t i = 0; i < _buckets.size(); i++)
        _buckets[i].clear();
}

template<typename KT, typename VT, typename HashFunction>
void HashMap<KT, VT, HashFunction>::insert(const KT &key, const VT &value) {
    auto index = get_bucket_index(key);
    auto& list = _buckets[index];
    auto it = list.find(Node(key, VT()));
    if (it != list.end()) {
        (*it)._value = value;
    }
    else {
        list.push_front(Node(key , value));
        _size++;
    }
    if (load_factor() > _Max_Load_Factor) {
        rehash(_buckets.size() * 2);
    }
}

template<typename KT, typename VT, typename HashFunction>
bool HashMap<KT, VT, HashFunction>::erase(const KT &key) {
    auto index = get_bucket_index(key);
    auto it = _buckets[index].find(Node(key , VT()));
    if (it != _buckets[index].end()) {
        _buckets[index].remove(it);
        _size--;
        return true;
    }
    else {
        return false;
    }
}

template<typename KT, typename VT, typename HashFunction>
HashMap<KT, VT, HashFunction> & HashMap<KT, VT, HashFunction>::operator=(const HashMap &other) {
    if (&other == this) {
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
    mVector<Bucket> new_buckets;
    new_buckets.resize(new_size);
    for (size_t i = 0; i < _buckets.size(); i++) {
        for (auto it = _buckets[i].begin(); it != _buckets[i].end(); ) {
            auto nodeIt = it;
            ++it;
            size_t newHash = _hashFunction((*nodeIt)._key) % new_size;
            new_buckets[newHash].push_back((*nodeIt));
            _buckets[i].remove(nodeIt);
        }
    }
    _buckets = new_buckets;
}

template<typename KT, typename VT, typename HashFunction>
float HashMap<KT, VT, HashFunction>::load_factor() const {
    return (float)_size/ _buckets.size();
}

