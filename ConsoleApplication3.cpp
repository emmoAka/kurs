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

void uniform_vector(vector<int>& arr, int min_val, int max_val)
{
    for (int i = min_val; i < max_val; i++) {
        arr.push_back(i);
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
    return { distance(arr.begin(), i),time_find };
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
    file << "size;linear_search;interpolation_search;find_search;linear_search_rand;interpolation_search_rand;find_search_rand\n";

    vector<int> arr, arr_2;
    random_device rd;
    mt19937 gen(rd());

    const int TEST_RUNS = 10000;

    for (int size = 2000; size <= 30000; size += 1000)
    {
        arr.clear();
        arr_2.clear();
        arr.reserve(size);
        arr_2.reserve(size);
        generate_random_data(arr, size);
        uniform_vector(arr_2, 0, size);
        sort(arr.begin(), arr.end());
        uniform_int_distribution<int> distrib(0, size - 1);

        long linear_ops = 0, inter_ops = 0, find_ops=0, rand_lin=0, rand_inter=0, rand_find=0;
        for (int t = 0; t < TEST_RUNS; t++) {
            int i = distrib(gen);
            int lin_key = arr_2[i];
            int rand_key = arr[i];
            pair <int, long> p = linear_search(arr, rand_key);
            rand_lin = rand_lin + p.second;
            p = interpolation_search(arr, rand_key);
            rand_inter = rand_inter + p.second;
            p = find_search(arr, rand_key);
            rand_find = rand_find + p.second;
            p = linear_search(arr_2, lin_key);
            linear_ops = linear_ops + p.second;
            p = interpolation_search(arr_2, lin_key);
            inter_ops = inter_ops + p.second;
            p = find_search(arr_2, lin_key);
            find_ops = find_ops + p.second;
        }

        add_to_file({ double(linear_ops) / TEST_RUNS, double(inter_ops) / TEST_RUNS, double(find_ops)/ TEST_RUNS,double(rand_lin) / TEST_RUNS, double(rand_inter) / TEST_RUNS, double(rand_find) / TEST_RUNS }, size, file);

    }
    file.close();
}