#include <iostream>
#include <unordered_map>
#include <list>
#include <thread>
#include <mutex>
#include <vector>
#include <random>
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

const int NUM_PAGES = 1000000;

mutex lock_;

void workerThread(TLB& tlb, unordered_map<int, int>& pageTable) {
    srand(time(nullptr)); // Инициализируем генератор случайных чисел
    for (int i = 0; i < 100000; ++i) {
        int vpn = rand() % NUM_PAGES;
        int pfn;
        std::lock_guard<std::mutex> guard(lock_);
        if (!tlb.find(vpn, pfn)) {
            tlb.insert(vpn, pageTable[vpn]);
        }
    }
}

int main() {
    TLB my_tlb(100); // Размер TLB равен 100 записей
    unordered_map<int, int> pageTable;
    for (int i = 0; i < NUM_PAGES; ++i) {
        pageTable[i] = i + 1000000;
    }

    vector<thread> workers;
    for (int i = 0; i < 4; ++i) {
        workers.emplace_back(workerThread, ref(my_tlb), ref(pageTable));
    }

    for (auto& w : workers) {
        w.join(); // Ждём завершения всех потоков
    }

    cout << "Hits: " << my_tlb.hits << ", Misses: " << my_tlb.misses << endl;
    cout << "Hit Rate: " << my_tlb.hitRate() * 100 << "%" << endl;

    return 0;
}
