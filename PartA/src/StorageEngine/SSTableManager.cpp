#include "SSTableManager.hpp"
#include <iostream>
#include <cstring> // For memcpy

void SSTableManager::flush(const std::map<std::string, std::string>& data) {
    std::string filename = "sstable_" + std::to_string(tiers_.size()) + ".bin";
    std::ofstream out(filename, std::ios::binary);
    
    // Write data in binary format
    write_binary(out, data);
    
    // Add to current tier
    tiers_.push_back({filename, {}});
    
    if(tiers_.size() % tier_size_ == 0) {
        compact_tier(tiers_.size() / tier_size_ - 1);
    }
}

void SSTableManager::write_binary(std::ofstream& out, const std::map<std::string, std::string>& data) {
    uint64_t offset = 0;
    
    // First pass: write all data and build index
    std::map<std::string, IndexEntry> index;
    for(const auto& [key, value] : data) {
        // Write key
        uint32_t key_size = key.size();
        out.write(reinterpret_cast<const char*>(&key_size), sizeof(key_size));
        out.write(key.data(), key_size);
        
        // Write value
        uint32_t value_size = value.size();
        out.write(reinterpret_cast<const char*>(&value_size), sizeof(value_size));
        out.write(value.data(), value_size);
        
        // Update index
        index[key] = {offset, value_size};
        offset += sizeof(key_size) + key_size + sizeof(value_size) + value_size;
    }
    
    // Second pass: write index at end of file
    uint64_t index_offset = offset;
    uint32_t index_size = index.size();
    out.write(reinterpret_cast<const char*>(&index_size), sizeof(index_size));
    
    for(const auto& [key, entry] : index) {
        uint32_t key_size = key.size();
        out.write(reinterpret_cast<const char*>(&key_size), sizeof(key_size));
        out.write(key.data(), key_size);
        out.write(reinterpret_cast<const char*>(&entry.offset), sizeof(entry.offset));
        out.write(reinterpret_cast<const char*>(&entry.value_size), sizeof(entry.value_size));
    }
    
    // Write index offset at the very end
    out.write(reinterpret_cast<const char*>(&index_offset), sizeof(index_offset));
}

std::string SSTableManager::get(const std::string& key) {
    for(auto it = tiers_.rbegin(); it != tiers_.rend(); ++it) {
        std::ifstream in(it->filename, std::ios::binary);
        if(!in) continue;

        // Jump to index offset
        in.seekg(-sizeof(uint64_t), std::ios::end);
        uint64_t index_offset;
        in.read(reinterpret_cast<char*>(&index_offset), sizeof(index_offset));
        
        // Read index
        in.seekg(index_offset);
        uint32_t index_size;
        in.read(reinterpret_cast<char*>(&index_size), sizeof(index_size));
        
        for(uint32_t i = 0; i < index_size; i++) {
            uint32_t key_size;
            in.read(reinterpret_cast<char*>(&key_size), sizeof(key_size));
            
            std::string current_key(key_size, '\0');
            in.read(&current_key[0], key_size);
            
            if(current_key == key) {
                uint64_t value_offset;
                uint32_t value_size;
                in.read(reinterpret_cast<char*>(&value_offset), sizeof(value_offset));
                in.read(reinterpret_cast<char*>(&value_size), sizeof(value_size));
                
                in.seekg(value_offset);
                std::string value(value_size, '\0');
                in.read(&value[0], value_size);
                return value;
            }
            
            // Skip offset and size if not matching
            in.seekg(sizeof(uint64_t) + sizeof(uint32_t), std::ios::cur);
        }
    }
    return "";
}


void SSTableManager::compact_tier(size_t tier) {
    if (tier >= tiers_.size() || tiers_[tier].index.empty()) {
        std::cerr << "No SSTables to compact in tier " << tier << std::endl;
        return;
    }

    // Use a map to store merged key-value pairs
    std::map<std::string, std::string> merged_data;

    // Read all SSTables in this tier
    for (const auto& sstable : tiers_) {
        std::ifstream file(sstable.filename, std::ios::binary);
        if (!file) {
            std::cerr << "Error opening SSTable: " << sstable.filename << std::endl;
            continue;
        }

        for (const auto& [key, entry] : sstable.index) {
            file.seekg(entry.offset);
            std::string value(entry.value_size, '\0');
            file.read(&value[0], entry.value_size);
            merged_data[key] = value;
        }
        file.close();
    }

    // Create a new SSTable for the compacted data
    std::string new_sstable = "sstable_compacted_" + std::to_string(tier) + ".dat";
    std::ofstream compacted_file(new_sstable, std::ios::binary);
    if (!compacted_file) {
        std::cerr << "Error creating compacted SSTable: " << new_sstable << std::endl;
        return;
    }

    write_binary(compacted_file, merged_data);
    compacted_file.close();

    // Remove old SSTables
    for (const auto& sstable : tiers_) {
        std::remove(sstable.filename.c_str());
    }

    tiers_.clear();
    tiers_.push_back({new_sstable, {}});  
}