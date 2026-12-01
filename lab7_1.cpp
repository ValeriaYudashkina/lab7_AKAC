#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
using namespace std;

const int N = 10000; //массив N*N
const int runs = 10; //число экспериментов

int main() {
    vector<vector<int>> a(N, vector<int>(N)); //двумерный массив N*N
    //обход по столбцам
    cout << "Обход по столбцам: " << endl;
    double sumCol = 0.0;
    for (int run = 0; run < runs; ++run) {
        auto start = chrono::high_resolution_clock::now();
        for (int j = 0; j < N; ++j) {
            for (int i = 0; i < N; ++i) {
                a[i][j] = i + j;
            }
        }
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double> d = end - start;
        cout << "Эксперимент " << setw(2) << (run + 1) << ": " << fixed << setprecision(6) << d.count() << " секунд" << endl;
        sumCol += d.count();
    }
    double avgCol = sumCol / runs;
    cout << "Среднее значение по столбцам: " << fixed << setprecision(6) << avgCol << " секунд" << endl << endl;
    
    //обход по строкам
    cout << "Обход по строкам: " << endl;
    double sumRow = 0.0;
    for (int run = 0; run < runs; ++run) {
        auto start = chrono::high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                a[i][j] = i + j;
            }
        }
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> d = end - start;
    cout << "Эксперимент " << setw(2) << (run + 1) << ": " << fixed << setprecision(6) << d.count() << " секунд" << endl;
    sumRow += d.count();
    }
    double avgRow = sumRow / runs;
    cout << "Среднее значение по строкам: " << fixed << setprecision(6) << avgRow << " секунд" << endl << endl;
    
    long long checksum = 0;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            checksum += a[i][j];
    cout << "Сумма: " << checksum << endl;
    cout << "Отношение столбцов к строкам: " << fixed << setprecision(3) << (avgCol / avgRow) << endl;
    return 0;
}
