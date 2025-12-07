#pragma once
#include <vector>
#include <xxhash.h>

/**
 * @class BloomFilter
 * @brief Implements a probabilistic data structure for fast key existence checks.
 */
class BloomFilter {
public:
    /**
     * @brief Constructs a Bloom filter with a given bit vector size.
     * @param size The size of the bit vector.
     */
    BloomFilter(size_t size = 1024 * 1024) : bits_(size) {}

    /**
     * @brief Adds a key to the Bloom filter.
     * @param key The key to add.
     */
    void add(const std::string& key) {
        auto h1 = XXH64(key.data(), key.size(), 0);
        auto h2 = XXH64(key.data(), key.size(), h1);
        bits_[h1 % bits_.size()] = true;
        bits_[h2 % bits_.size()] = true;
    }

    /**
     * @brief Checks if a key is possibly present in the Bloom filter.
     * @param key The key to check.
     * @return True if the key may be present, false if definitely not.
     */
    bool contains(const std::string& key) const {
        auto h1 = XXH64(key.data(), key.size(), 0);
        auto h2 = XXH64(key.data(), key.size(), h1);
        return bits_[h1 % bits_.size()] && bits_[h2 % bits_.size()];
    }

    /**
     * @brief Returns the Bloom filter's size in memory.
     * @return Size of the bit vector.
     */
    size_t size() const { return bits_.size(); }

private:
    std::vector<bool> bits_; ///< Bit vector for Bloom filter.
};
