#include <iostream>
#include <unordered_map>
#include <list>
#include <chrono>
#include <random>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;

struct TLBEntry {
    int virtualPageNumber;
    int physicalFrameNumber;
};

class TLB {
public:
    unordered_map<int, list<TLBEntry>::iterator> cacheMap;
    list<TLBEntry> entries;
    const unsigned int capacity;
    unsigned hits = 0;
    unsigned misses = 0;

    explicit TLB(unsigned int cap) : capacity(cap) {}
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

bool directLookup(unordered_map<int, int>& pages, int vpn, int& pfn) {
    auto it = pages.find(vpn);
    if (it != pages.end()) {
        pfn = it->second;
        return true;
    }
    return false;
}

int main() {
	const int NUM_PAGES = 1000000;
	const int TEST_ITERATIONS = 1000000;
	const unsigned TLB_SIZE = 1000;
	
    vector<int> vpns(NUM_PAGES);
    iota(begin(vpns), end(vpns), 0);
    shuffle(begin(vpns), end(vpns), default_random_engine());
	
	unordered_map<int, int> pageTable;
    for (int i = 0; i < NUM_PAGES; ++i) {
        pageTable[i] = i + 1000000;
    }

    // Замеры времени без TLB
    auto startTimeNoTLB = std::chrono::high_resolution_clock::now();
    long long sumNoTLB = 0;
    for (int i = 0; i < TEST_ITERATIONS; ++i) {
        int vpn = vpns[rand() % NUM_PAGES];
        int pfn;
        if (directLookup(pageTable, vpn, pfn)) {
            sumNoTLB += pfn;
        }
    }
    auto endTimeNoTLB = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsedNoTLB = endTimeNoTLB - startTimeNoTLB;

    // Замеры времени с TLB
    TLB my_tlb(TLB_SIZE);
    auto startTimeWithTLB = std::chrono::high_resolution_clock::now();
    long long sumWithTLB = 0;
    for (int i = 0; i < TEST_ITERATIONS; ++i) {
        int vpn = vpns[rand() % NUM_PAGES];
        int pfn;
        if (!my_tlb.find(vpn, pfn)) {
            my_tlb.insert(vpn, pageTable[vpn]);
        }
        sumWithTLB += pfn;
    }
    auto endTimeWithTLB = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsedWithTLB = endTimeWithTLB - startTimeWithTLB;

    std::cout << "Elapsed without TLB: " << elapsedNoTLB.count() << " seconds" << endl;
    std::cout << "Elapsed with TLB: " << elapsedWithTLB.count() << " seconds" << endl;
    std::cout << "Hits: " << my_tlb.hits << ", Misses: " << my_tlb.misses << endl;
    std::cout << "Hit Rate: " << my_tlb.hitRate() * 100 << "%" << endl;
    std::cout << "Sums: " << sumNoTLB << " / " << sumWithTLB << endl;

    return 0;
}

