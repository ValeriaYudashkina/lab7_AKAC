#include <iostream>
#include <unordered_map>
#include <list>
#include <queue>
#include <random>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;

struct TLBEntry {
    int virtualPageNumber;
    int physicalFrameNumber;
};

//класс LRU (Last Recently Used)
class TLBLRU {
public:
    unordered_map<int, list<TLBEntry>::iterator> cacheMap;
    list<TLBEntry> entries;
    unsigned capacity;
    unsigned hits = 0, misses = 0;

    explicit TLBLRU(unsigned int cap) : capacity(cap) {}
    
    bool find(int vpn, int& pfn) {
        auto it = cacheMap.find(vpn);
        if (it != cacheMap.end()) {
            ++hits;
            entries.splice(entries.begin(), entries, it->second);
            pfn = (*it->second).physicalFrameNumber;
            return true;
        }
        ++misses;
        return false;
    }
    void insert(int vpn, int pfn) {
        if (cacheMap.find(vpn) != cacheMap.end()) {
            entries.erase(cacheMap.at(vpn));
        }
        if (entries.size() >= capacity) {
            cacheMap.erase(entries.back().virtualPageNumber);
            entries.pop_back();
        }
        entries.push_front({vpn, pfn});
        cacheMap[vpn] = entries.begin();
    }
    double hitRate() const {
        return static_cast<double>(hits) / (hits + misses);
    }
};

//класс FIFO (First In First Out)
class TLBFIFO {
public:
    unordered_map<int, int> cacheMap;
    queue<int> order;
    unsigned capacity;
    unsigned hits = 0, misses = 0;

    explicit TLBFIFO(unsigned cap) : capacity(cap) {}
    
    bool find(int vpn, int& pfn) {
        auto it = cacheMap.find(vpn);
        if (it != cacheMap.end()) {
            ++hits;
            pfn = it->second;
            return true;
        }
        ++misses;
        return false;
    }
    void insert(int vpn, int pfn) {
        if (cacheMap.find(vpn) != cacheMap.end()) {
            cacheMap[vpn] = pfn;
            return;
        }
        if (cacheMap.size() >= capacity) {
            int old = order.front();
            order.pop();
            cacheMap.erase(old);
        }
        cacheMap[vpn] = pfn;
        order.push(vpn);
    }
    double hitRate() const {
        return static_cast<double>(hits) / (hits + misses);
    }
};

//класс Random Replacement
class TLBRandom {
public:
    unordered_map<int, int> cacheMap;
    vector<int> keys;
    unsigned capacity;
    unsigned hits = 0, misses = 0;
    mt19937 rng{12345};

    explicit TLBRandom(unsigned cap) : capacity(cap) {}
    
    bool find(int vpn, int& pfn) {
        auto it = cacheMap.find(vpn);
        if (it != cacheMap.end()) {
            ++hits;
            pfn = it->second;
            return true;
        }
        ++misses;
        return false;
    }
    void insert(int vpn, int pfn) {
        if (cacheMap.find(vpn) != cacheMap.end()) {
            cacheMap[vpn] = pfn;
            return;
        }
        if (cacheMap.size() >= capacity) {
            uniform_int_distribution<size_t> d(0, keys.size() - 1);
            size_t idx = d(rng);
            int old = keys[idx];
            keys[idx] = keys.back();
            keys.pop_back();
            cacheMap.erase(old);
        }
        cacheMap[vpn] = pfn;
        keys.push_back(vpn);
    }
    double hitRate() const {
        return static_cast<double>(hits) / (hits + misses);
    }
};

template <typename TLBType>
void runTest(TLBType& tlb, const vector<int>& vpns, const unordered_map<int, int>& pageTable, int iterations) {
    for (int i = 0; i < iterations; ++i) {
        int vpn = vpns[rand() % vpns.size()];
        int pfn;
        if (!tlb.find(vpn, pfn)) {
            tlb.insert(vpn, pageTable.at(vpn));
        }
    }
}

int main() {
	const int NUM_PAGES = 10000;
	const int TEST_ITERATIONS = 100000;
	const unsigned TLB_SIZE = 100;
	
    vector<int> vpns(NUM_PAGES);
    iota(begin(vpns), end(vpns), 0);
    shuffle(begin(vpns), end(vpns), default_random_engine(42));
	
	unordered_map<int, int> pageTable;
    for (int i = 0; i < NUM_PAGES; ++i) {
        pageTable[i] = i + 1000000;
    }
    
    {
        TLBLRU tlb(TLB_SIZE);
        runTest(tlb, vpns, pageTable, TEST_ITERATIONS);
        cout << "LRU. Hits = " << tlb.hits << ", Misses = " << tlb.misses << ", Hit Rate = " << tlb.hitRate() * 100 << "%" << endl;
    }
    {
        TLBFIFO tlb(TLB_SIZE);
        runTest(tlb, vpns, pageTable, TEST_ITERATIONS);
        cout << "FIFO. Hits = " << tlb.hits << ", Misses = " << tlb.misses << ", Hit Rate = " << tlb.hitRate() * 100 << "%" << endl;
    }
    {
        TLBRandom tlb(TLB_SIZE);
        runTest(tlb, vpns, pageTable, TEST_ITERATIONS);
        cout << "Random. Hits = " << tlb.hits << ", Misses = " << tlb.misses << ", Hit Rate = " << tlb.hitRate() * 100 << "%" << endl;
    }
    return 0;
}
