#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <utility>
#include <algorithm>
#include <random>
#include <chrono>

using namespace std;
void generate_random_data(vector<int>& arr, int size)
{
    mt19937 gen(10);
    uniform_int_distribution<int> dist(1, 1000000);
    for (int i = 0;i < size;i++) {
        arr.push_back(dist(gen));
    }
}

pair<int, long> linear_search(const vector<int>& arr, int key) {
    auto start_lin = chrono::high_resolution_clock::now();
    for (int i = 0;i < arr.size();i++) {
        if (arr[i] == key) {
            auto end_lin = chrono::high_resolution_clock::now();
            double time_lin = chrono::duration_cast<chrono::nanoseconds>(end_lin - start_lin).count();
            return { i,time_lin };
        }
    }
    auto end_lin = chrono::high_resolution_clock::now();
    double time_lin = chrono::duration_cast<chrono::nanoseconds>(end_lin - start_lin).count();
    return{ -1,time_lin };
}
pair <int, long> find_search(const vector<int>& arr, int key) {
    auto start_find = chrono::high_resolution_clock::now();
    auto i = find(arr.begin(), arr.end(), key);
    auto end_find = chrono::high_resolution_clock::now();
    double time_find = chrono::duration_cast<chrono::nanoseconds>(end_find - start_find).count();
    return { arr[distance(arr.begin(), i)],time_find };
}
pair<int, long> interpolation_search(const vector<int>& arr, int key)
{
    int left = 0;
    int right = arr.size() - 1;
    auto start_inter = chrono::high_resolution_clock::now();
    while (left <= right &&
        key >= arr[left] &&
        key <= arr[right])
    {
        if (arr[left] == arr[right])
        {
            if (arr[left] == key)
            {
                auto end_inter = chrono::high_resolution_clock::now();
                double time_inter = chrono::duration_cast<chrono::nanoseconds>(end_inter - start_inter).count();
                return { left, time_inter };
            }
            auto end_inter = chrono::high_resolution_clock::now();
            double time_inter = chrono::duration_cast<chrono::nanoseconds>(end_inter - start_inter).count();
            return { -1, time_inter };
        }
        int pos = left +
            (key - arr[left]) * (right - left)
            / (arr[right] - arr[left]);
        if (pos < left)  pos = left;
        if (pos > right) pos = right;
        if (arr[pos] == key) {
            auto end_inter = chrono::high_resolution_clock::now();
            double time_inter = chrono::duration_cast<chrono::nanoseconds>(end_inter - start_inter).count();
            return { pos, time_inter };
        }
        if (arr[pos] < key)
        {
            left = pos + 1;
        }
        else {
            right = pos - 1;
        }
    }

    auto end_inter = chrono::high_resolution_clock::now();
    double time_inter = chrono::duration_cast<chrono::nanoseconds>(end_inter - start_inter).count();
    return { -1, time_inter };
}

void add_to_file(const vector<double>& res, int n, ofstream& file)
{
    file << n << ";";
    for (int k = 0; k < res.size(); k++)
        file << int(res[k]) << ";";
    file << "\n";
}

int main()
{
    ofstream file("kur.csv");
    file << "size;linear_search;interpolation_search;find_search\n";

    vector<int> arr;
    random_device rd;
    mt19937 gen(rd());

    const int TEST_RUNS = 10000;

    for (int size = 2000; size <= 30000; size += 1000)
    {
        arr.clear();
        arr.reserve(size);
        generate_random_data(arr, size);
        uniform_int_distribution<int> distrib(0, size - 1);

        long lin_linear_ops = 0, lin_inter_ops = 0, lin_find_ops=0;
        for (int t = 0; t < TEST_RUNS; t++) {
            int i = distrib(gen);
            int lin_key = arr[i];
            pair <int, long> p = linear_search(arr, lin_key);
            lin_linear_ops = lin_linear_ops + p.second;
            p = interpolation_search(arr, lin_key);
            lin_inter_ops = lin_inter_ops + p.second;
            p = find_search(arr, lin_key);
            lin_find_ops = lin_find_ops + p.second;
        }

        add_to_file({ double(lin_linear_ops) / TEST_RUNS, double(lin_inter_ops) / TEST_RUNS, double(lin_find_ops) / TEST_RUNS }, size, file);

    }
    file.close();
}