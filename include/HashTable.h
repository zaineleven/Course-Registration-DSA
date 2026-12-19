// HashTable.h
// Module 2 (Course catalogue and graph) - Owner: Abdullah Ghaffar
// Hash table with separate chaining. It doubles its bucket array when the
// load factor would pass 0.75, so chains stay short.
//   insert / get / remove / contains ..... O(1) average, O(n) worst
//   resize ............................... O(n), amortised O(1) per insert
// Used for: course code -> Course* (catalogue) and course code -> vertex id
// (the graph's index).
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>

// djb2 string hash.
inline unsigned long hashKey(const std::string& s) {
    unsigned long h = 5381;
    for (unsigned int i = 0; i < s.size(); i++)
        h = h * 33 + (unsigned char)s[i];
    return h;
}

// Integer mixing hash, so consecutive IDs spread over buckets.
inline unsigned long hashKey(int k) {
    unsigned long x = (unsigned long)(unsigned int)k;
    x = ((x >> 16) ^ x) * 0x45d9f3bUL;
    x = ((x >> 16) ^ x) * 0x45d9f3bUL;
    x = (x >> 16) ^ x;
    return x;
}

template <typename K, typename V>
class HashNode {
public:
    K key;
    V value;
    HashNode<K, V>* next;

    HashNode(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
};

template <typename K, typename V>
class HashTable {
private:
    HashNode<K, V>** buckets;
    int capacity;
    int count;
    static constexpr double LOAD_FACTOR = 0.75;

    int hash(const K& key) const {
        return (int)(hashKey(key) % (unsigned long)capacity);
    }

    // Rehash every node into a bucket array about twice as large.
    // Nodes are moved, not copied, so no allocation happens per element.
    void resize() {
        int oldCapacity = capacity;
        HashNode<K, V>** old = buckets;
        capacity = oldCapacity * 2 + 1;
        buckets = new HashNode<K, V>*[capacity];
        for (int i = 0; i < capacity; i++) buckets[i] = nullptr;
        for (int i = 0; i < oldCapacity; i++) {
            HashNode<K, V>* n = old[i];
            while (n != nullptr) {
                HashNode<K, V>* next = n->next;
                int idx = hash(n->key);
                n->next = buckets[idx];
                buckets[idx] = n;
                n = next;
            }
        }
        delete[] old;
    }

public:
    explicit HashTable(int initialCapacity = 17) : capacity(initialCapacity < 1 ? 17 : initialCapacity), count(0) {
        buckets = new HashNode<K, V>*[capacity];
        for (int i = 0; i < capacity; i++) buckets[i] = nullptr;
    }

    HashTable(const HashTable<K, V>&) = delete;
    HashTable<K, V>& operator=(const HashTable<K, V>&) = delete;

    ~HashTable() {
        clear();
        delete[] buckets;
    }

    // Returns false (and changes nothing) if the key already exists.
    bool insert(const K& key, const V& value) {
        if (contains(key)) return false;
        if (count + 1 > capacity * LOAD_FACTOR) resize();
        int idx = hash(key);
        HashNode<K, V>* n = new HashNode<K, V>(key, value);
        n->next = buckets[idx];
        buckets[idx] = n;
        count++;
        return true;
    }

    // Pointer to the stored value, or nullptr if the key is missing.
    V* get(const K& key) const {
        for (HashNode<K, V>* n = buckets[hash(key)]; n != nullptr; n = n->next)
            if (n->key == key) return &n->value;
        return nullptr;
    }

    bool remove(const K& key) {
        int idx = hash(key);
        HashNode<K, V>* prev = nullptr;
        HashNode<K, V>* n = buckets[idx];
        while (n != nullptr && !(n->key == key)) {
            prev = n;
            n = n->next;
        }
        if (n == nullptr) return false;
        if (prev == nullptr) buckets[idx] = n->next;
        else prev->next = n->next;
        delete n;
        count--;
        return true;
    }

    bool contains(const K& key) const { return get(key) != nullptr; }
    int size() const { return count; }
    bool isEmpty() const { return count == 0; }
    int getCapacity() const { return capacity; }

    // Calls visit(key, value) for every entry (bucket order, not sorted).
    template <typename F>
    void forEach(F visit) const {
        for (int i = 0; i < capacity; i++)
            for (HashNode<K, V>* n = buckets[i]; n != nullptr; n = n->next)
                visit(n->key, n->value);
    }

    // Length of the longest chain - used in the statistics report.
    int longestChain() const {
        int best = 0;
        for (int i = 0; i < capacity; i++) {
            int len = 0;
            for (HashNode<K, V>* n = buckets[i]; n != nullptr; n = n->next) len++;
            if (len > best) best = len;
        }
        return best;
    }

    void clear() {
        for (int i = 0; i < capacity; i++) {
            HashNode<K, V>* n = buckets[i];
            while (n != nullptr) {
                HashNode<K, V>* next = n->next;
                delete n;
                n = next;
            }
            buckets[i] = nullptr;
        }
        count = 0;
    }
};

#endif
