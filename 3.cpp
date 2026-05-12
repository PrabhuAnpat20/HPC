#include <iostream>
#include <vector>
#include <cstdlib>
#include <omp.h>
using namespace std;

long long sum(int n, vector<int> arr)
{
    long long sum = 0;
    for (int i = 0; i < n; i++)
    {
        sum += arr[i];
    }
    return sum;
}
long long sumP(int n, vector<int> arr)
{
    long long sum = 0;
#pragma omp parallel for reduction(+ : sum)
    for (int i = 0; i < n; i++)
    {
        sum += arr[i];
    }
    return sum;
}

int min(int n, vector<int> arr)
{
    int min_val = arr[0];
    for (int i = 0; i < n; i++)
    {
        if (arr[i] < min_val)
        {
            min_val = arr[i];
        }
    }
    return min_val;
}

int minP(int n, vector<int> arr)
{
    int min_val = arr[0];
#pragma omp parallel for reduction(min : min_val)
    for (int i = 0; i < n; i++)
    {
        if (arr[i] < min_val)
        {
            min_val = arr[i];
        }
    }
    return min_val;
}
int max(int n, vector<int> arr)
{
    int max_val = arr[0];
    for (int i = 0; i < n; i++)
    {
        if (arr[i] > max_val)
        {
            max_val = arr[i];
        }
    }
    return max_val;
}

int maxP(int n, vector<int> arr)
{
    int max_val = arr[0];
#pragma omp parallel for reduction(max : max_val)
    for (int i = 0; i < n; i++)
    {
        if (arr[i] > max_val)
        {
            max_val = arr[i];
        }
    }
    return max_val;
}

long long avg(int n, vector<int> arr)
{
    long long Sum = sum(n, arr);
    return Sum / n;
}
long long avgP(int n, vector<int> arr)
{
    long long Sum = sumP(n, arr);
    return Sum / n;
}

int main()
{
    int n = 200000;
    vector<int> arr;
    for (int i = 0; i < n; i++)
    {
        arr.push_back(rand() % 300000);
    }

    double start, end;

    cout << "--------------Seq Sum----------------" << endl;
    start = omp_get_wtime();
    cout << sum(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "--------------Parallel Sum----------------" << endl;
    start = omp_get_wtime();
    cout << sumP(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "--------------Seq Min----------------" << endl;
    start = omp_get_wtime();
    cout << min(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "--------------Parallel Min----------------" << endl;
    start = omp_get_wtime();
    cout << minP(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "--------------Seq Max----------------" << endl;
    start = omp_get_wtime();
    cout << max(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "--------------Parallel Max----------------" << endl;
    start = omp_get_wtime();
    cout << maxP(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "--------------Seq Avg----------------" << endl;
    start = omp_get_wtime();
    cout << avg(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "--------------Parallel Avg----------------" << endl;
    start = omp_get_wtime();
    cout << avgP(n, arr) << endl;
    end = omp_get_wtime();
    cout << end - start << endl;

    return 0;
}