#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <utility>
#include <algorithm>
#include <random>
#include <chrono>

using namespace std;
void generate_random_data(vector<long long>& arr, long long size)
{
    mt19937 gen(10);
    uniform_int_distribution<long long> dist(1, 100000);
    for (long long i = 0;i < size;i++) {
        arr.push_back(pow(dist(gen),3));
    }
}

void uniform_vector(vector<long long>& arr, long long size)
{
    mt19937 gen(10);
    uniform_int_distribution<long long> dist(1, 100000);
    for (long long i = 0;i < size;i++) {
        arr.push_back(dist(gen));
    }
}

pair<long long, long> linear_search(const vector<long long>& arr, long long key) {
    auto start_lin = chrono::high_resolution_clock::now();
    for (long long i = 0;i < arr.size();i++) {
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
pair <long long, long> find_search(const vector<long long>& arr, long long key) {
    auto start_find = chrono::high_resolution_clock::now();
    auto i = find(arr.begin(), arr.end(), key);
    auto end_find = chrono::high_resolution_clock::now();
    double time_find = chrono::duration_cast<chrono::nanoseconds>(end_find - start_find).count();
    return { distance(arr.begin(), i),time_find };
}
pair<long long, long> interpolation_search(const vector<long long>& arr, long long key)
{
    long long left = 0;
    long long right = arr.size() - 1;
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
        long long pos = left +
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

void add_to_file(const vector<double>& res, long long n, ofstream& file)
{
    file << n << ";";
    for (long long k = 0; k < res.size(); k++)
        file << long long(res[k]) << ";";
    file << "\n";
}

int main()
{
    ofstream file("kur.csv");
    file << "size;linear_search;interpolation_search;find_search;linear_search_rand;interpolation_search_rand;find_search_rand;sort\n";

    vector<long long> arr, arr_2;
    random_device rd;
    mt19937 gen(rd());

    const long long TEST_RUNS = 10000;

    for (long long size = 2000; size <= 30000; size += 1000)
    {
        arr.clear();
        arr_2.clear();
        arr.reserve(size);
        arr_2.reserve(size);
        generate_random_data(arr, size);
        uniform_vector(arr_2, size);
        sort(arr_2.begin(), arr_2.end());
        auto start_sort = chrono::high_resolution_clock::now();
        sort(arr.begin(), arr.end());
        auto end_sort = chrono::high_resolution_clock::now();
        double time_sort = chrono::duration_cast<chrono::nanoseconds>(end_sort - start_sort).count();
        uniform_int_distribution<long long> distrib(0, size - 1);

        long linear_ops = 0, inter_ops = 0, find_ops=0, rand_lin=0, rand_inter=0, rand_find=0;
        for (long long t = 0; t < TEST_RUNS; t++) {
            long long i = distrib(gen);
            long long lin_key = arr_2[i];
            long long rand_key = arr[i];
            pair <long long, long> p = linear_search(arr, rand_key);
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

        add_to_file({ double(linear_ops) / TEST_RUNS, double(inter_ops) / TEST_RUNS, double(find_ops)/ TEST_RUNS,double(rand_lin) / TEST_RUNS, double(rand_inter) / TEST_RUNS, double(rand_find) /TEST_RUNS, double(time_sort)/ TEST_RUNS }, size, file);

    }
    file.close();
}