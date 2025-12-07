#pragma once
#include <string>
#include <vector>
#include <map>
#include <cstdint>
#include <fstream>

class SSTableManager {
public:
    struct IndexEntry {
        uint64_t offset;
        uint32_t value_size;
    };

    void flush(const std::map<std::string, std::string>& data);
    std::string get(const std::string& key);

private:
    struct SSTable {
        std::string filename;
        std::map<std::string, IndexEntry> index;
    };

    std::vector<SSTable> tiers_;
    const size_t tier_size_ = 10;
    
    void compact_tier(size_t tier);
    void write_binary(std::ofstream& out, const std::map<std::string, std::string>& data);
};