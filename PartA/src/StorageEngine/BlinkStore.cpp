#include "../StorageEngine/BlinkStore.hpp"  // ✅ Works from Part B
#include <iostream>
#include <sys/sysinfo.h>  // ✅ Get system RAM info on Linux

/**
 * @brief Get available system RAM.
 * @return Total available RAM in bytes.
 */
size_t getAvailableRAM() {
    struct sysinfo info;
    if (sysinfo(&info) == 0) {
        return info.freeram;  // Returns free RAM in bytes
    }
    return 1024 * 1024 * 1024;  // Default: Assume 1GB if sysinfo fails
}

/**
 * @brief Constructs BlinkStore with dynamic memory limits.
 * @param maxMemory User-defined max RAM usage (0 = auto-detect).
 */
BlinkStore::BlinkStore(size_t maxMemory) : cache_(1000) {
    if (maxMemory == 0) {
        maxMemory_ = getAvailableRAM() * 0.50;  
    } else {
        maxMemory_ = maxMemory;
    }
    std::cout << "[INFO] BlinkStore max memory: " << maxMemory_ / (1024 * 1024) << " MB" << std::endl;
}
/**
 * @brief Sets a key-value pair in the store.
 * @param key The key to store.
 * @param value The value associated with the key.
 */

void BlinkStore::set(const std::string& key, const std::string& value) {
    // Update memtable
    MemTableEntry entry{value};
    memtable_size_ += key.size() + entry.size();
    memtable_[key] = entry;

    // Update Bloom filter
    bloom_filter_.add(key);

    // Cache the value for fast access
    cache_.put(key, value);

    // If memory usage is too high, force a flush
    if (getCurrentMemoryUsage() >= maxMemory_ * 0.80) {
        std::cout << "[WARN] Memory usage high, flushing memtable." << std::endl;
        flush_memtable_to_sstable();
    }

    // Flush memtable if it exceeds the threshold
    if (memtable_size_ >= max_memtable_size_) {
        flush_memtable_to_sstable();
    }
}

std::string BlinkStore::get(const std::string& key) {
    // Check cache first
    if (auto cached = cache_.get(key)) return *cached;

    // Check memtable
    if (memtable_.count(key)) {
        if (memtable_[key].deleted) return "";
        return memtable_[key].value;
    }

    // Check SSTables
    if (bloom_filter_.contains(key)) {
        auto value = sstable_manager_.get(key);
        if (!value.empty()) cache_.put(key, value);
        return value;
    }
    return "";
}

bool BlinkStore::del(const std::string& key) {
    bool existed = false;

    // ✅ Remove from Memtable
    if (memtable_.count(key) && !memtable_[key].deleted) {
        memtable_[key].deleted = true;
        existed = true;
    }

    // ✅ Remove from Cache
    if (cache_.get(key)) {
        cache_.remove(key);  // ✅ Ensure key is evicted from cache
        existed = true;
    }

    // ✅ Bloom filter remains unchanged (False positives OK)
    return existed;
}

void BlinkStore::flush_memtable_to_sstable() {
    std::map<std::string, std::string> data;
    for (const auto& [key, entry] : memtable_) {
        if (!entry.deleted) data[key] = entry.value;
    }

    sstable_manager_.flush(data);
    memtable_.clear();
    memtable_size_ = 0;
    std::cout << "[INFO] Memtable flushed to SSTables." << std::endl;
}

void BlinkStore::evict_cache() {
    // Evict least recently used items when cache reaches capacity
    while (cache_.size() >= 1000 || getCurrentMemoryUsage() >= maxMemory_ * 0.80) {
        cache_.evict(); // Call eviction method from LRUCache2Q
    }
}

/**
 * @brief Get current memory usage of BlinkDB.
 * @return Estimated memory usage in bytes.
 */
size_t BlinkStore::getCurrentMemoryUsage() {
    return memtable_size_ + cache_.size() * sizeof(std::string) * 2 + bloom_filter_.size();
}
