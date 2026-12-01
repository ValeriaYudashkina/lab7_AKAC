#include <iostream>
#include <unordered_map>
#include <list>
#include <chrono>
#include <random>
#include <vector>
#include <algorithm>
struct TLBEntry {
    int virtualPageNumber;
    int physicalFrameNumber;
};
class TLB {
private:
    std::unordered_map<int, std::list<TLBEntry>::iterator> cacheMap;
    std::list<TLBEntry> entries;
    const unsigned int capacity;
public:
    explicit TLB(unsigned int cap) : capacity(cap) {}
    bool find(int vpn, int& pfn) {
        auto it = cacheMap.find(vpn);
        if (it != cacheMap.end()) {
            entries.splice(entries.begin(), entries, it->second);
            pfn = (*it->second).physicalFrameNumber;
            return true;
        }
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
};
int main() {
    TLB my_tlb(4); // Создаем TLB емкостью 4 записи
    // Моделируем обращение к страницам
    int pfn;
    if (!my_tlb.find(1, pfn)) {
        my_tlb.insert(1, 100); // Первая запись
    }
    if (!my_tlb.find(2, pfn)) {
        my_tlb.insert(2, 200); // Вторая запись
    }
    if (!my_tlb.find(3, pfn)) {
        my_tlb.insert(3, 300); // Третья запись
    }
    if (!my_tlb.find(4, pfn)) {
        my_tlb.insert(4, 400); // Четвертая запись
    }
    // Проверка попадание в TLB
    if (my_tlb.find(2, pfn)) {
        std::cout << "Found page 2 at frame " << pfn << "\n";
    }
    // Пятая запись, вытесняя предыдущую
    if (!my_tlb.find(5, pfn)) {
        my_tlb.insert(5, 500);
    }
    return 0;
}
