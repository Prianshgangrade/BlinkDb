#pragma once
#include <list>
#include <unordered_map>
#include <optional>

template<typename K, typename V>
class LRUCache2Q {
public:
    explicit LRUCache2Q(size_t capacity) : capacity_(capacity) {}

    void put(const K& key, const V& value) {
        if (in_cache_.size() + out_cache_.size() >= capacity_) evict();
        in_list_.push_front(key);
        in_cache_[key] = {value, in_list_.begin()};
    }

    std::optional<V> get(const K& key) {
        if (auto it = in_cache_.find(key); it != in_cache_.end()) {
            in_list_.splice(in_list_.begin(), in_list_, it->second.second);
            return it->second.first;
        }
        return std::nullopt;
    }

    void remove(const K& key) {
        // ✅ Prevent double deletion
        if (in_cache_.count(key)) {
            in_list_.erase(in_cache_[key].second);
            in_cache_.erase(key);
        } 
        if (out_cache_.count(key)) {
            out_list_.erase(out_cache_[key].second);
            out_cache_.erase(key);
        }
    }

    size_t size() const {
        return in_cache_.size() + out_cache_.size();
    }

    void evict();

private:
    size_t capacity_;
    std::list<K> in_list_, out_list_;
    std::unordered_map<K, std::pair<V, typename std::list<K>::iterator>> in_cache_, out_cache_;
};

// ✅ Define evict() outside the class
template<typename K, typename V>
void LRUCache2Q<K, V>::evict() {
    if (!out_list_.empty()) {
        out_cache_.erase(out_list_.back());
        out_list_.pop_back();
    } else if (!in_list_.empty()) {
        in_cache_.erase(in_list_.back());
        in_list_.pop_back();
    }
}
