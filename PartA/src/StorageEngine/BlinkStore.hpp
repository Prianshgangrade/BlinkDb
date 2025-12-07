/**
 * @file BlinkStore.hpp
 * @details This class implements an efficient key-value store with caching, 
 * Bloom filters, 
 */

#pragma once
#include <string>
#include <unordered_map>
#include "../storageEngine/SSTableManager.hpp"  // ✅ Now correctly references Part A
#include "../StorageEngine/BloomFilter.hpp"
#include "../StorageEngine/LRUCache2Q.hpp"

/**
 * @class BlinkStore
 * @brief A high-performance key-value store with Map
 */

class BlinkStore {
public:
    /**
     * @brief Constructs BlinkStore with dynamic memory limits.
     * @param maxMemory User-defined max RAM usage (0 = auto-detect).
     */
    explicit BlinkStore(size_t maxMemory = 0);

     /**
     * @brief Sets a key-value pair in the store.
     * @param key The key to store.
     * @param value The value associated with the key.
     */

    void set(const std::string& key, const std::string& value);
    /**
     * @brief Retrieves a value by key.
     * @param key The key to fetch.
     * @return The value if found, otherwise an empty string.
     */

    std::string get(const std::string& key);
    /**
     * @brief Deletes a key from the store.
     * @param key The key to delete.
     * @return True if the key existed and was deleted, false otherwise.
     */
    bool del(const std::string& key);

private:
    struct MemTableEntry {
        std::string value;
        bool deleted = false;
        size_t size() const { return value.size() + sizeof(bool); }
    };

    std::unordered_map<std::string, MemTableEntry> memtable_;
    size_t memtable_size_ = 0;
    SSTableManager sstable_manager_;
    BloomFilter bloom_filter_;
    LRUCache2Q<std::string, std::string> cache_;

    // ✅ New Dynamic Memory Limit Variables
    const size_t max_memtable_size_ = 512 * 1024;  // Flush memtable at 512KB instead of 1MB
    const size_t lru_cache_limit = 500;            // Store fewer keys in cache
    const size_t bloom_filter_size = 512 * 1024;   //Reduce Bloom filter memory usage
    size_t maxMemory_;  // Stores max memory limit for BlinkDB

    // ✅ New Helper Functions
    void flush_memtable_to_sstable();
    void evict_cache();
    size_t getCurrentMemoryUsage();  //Function to monitor RAM usage
};


