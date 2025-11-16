#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>
#include <string>

class ArrayGenerator {
 private:
  std::vector<int> randomData;
  std::vector<int> reversedData;
  std::vector<int> nearlySortedData;

 public:
  ArrayGenerator() {
    randomData.resize(100000);
    reversedData.resize(100000);
    nearlySortedData.resize(100000);

    std::mt19937 rng(1234567);
    std::uniform_int_distribution<int> dist(0, 10000);

    for (int i = 0; i < 100000; i++) {
      randomData[i] = dist(rng);
    }
    for (int i = 0; i < 100000; i++) {
      reversedData[i] = 100000 - i;
    }
    for (int i = 0; i < 100000; i++) {
      nearlySortedData[i] = i;
    }
    for (int k = 0; k < 200; k++) {
      int i = dist(rng) % 100000;
      int j = dist(rng) % 100000;
      std::swap(nearlySortedData[i], nearlySortedData[j]);
    }
  }

  std::vector<int> getRandom(int n) {
    return std::vector<int>(randomData.begin(), randomData.begin() + n);
  }

  std::vector<int> getReversed(int n) {
    return std::vector<int>(reversedData.begin(), reversedData.begin() + n);
  }

  std::vector<int> getNearlySorted(int n) {
    return std::vector<int>(nearlySortedData.begin(), nearlySortedData.begin() + n);
  }
};

void insertionSort(std::vector<int>& a, int l, int r) {
  for (int i = l + 1; i <= r; ++i) {
    int cur = a[i];
    int j = i - 1;
    while (j >= l && a[j] > cur) {
      a[j + 1] = a[j];
      j--;
    }
    a[j + 1] = cur;
  }
}

void sink(std::vector<int>& a, int k, int N, int l) {
  while (true) {
    int left = 2 * (k - l) + 1 + l;
    int right = left + 1;
    int largest = k;
    if (left < l + N && a[left] > a[largest]) {
      largest = left;
    }
    if (right < l + N && a[right] > a[largest]) {
      largest = right;
    }
    if (largest == k) {
      break;
    }
    std::swap(a[k], a[largest]);
    k = largest;
  }
}

void buildMaxHeap(std::vector<int>& a, int l, int r) {
  int N = r - l + 1;
  for (int i = l + (N / 2 - 1); i >= l; --i) {
    sink(a, i, N, l);
  }
}

void heapSort(std::vector<int>& a, int l, int r) {
  int N = r - l + 1;
  buildMaxHeap(a, l, r);
  for (int i = r; i > l; --i) {
    std::swap(a[l], a[i]);
    sink(a, l, i - l, l);
  }
}

int part(std::vector<int>& a, int l, int r) {
  static std::mt19937 rng(123456789);
  if (l >= r) {
    return l;
  }
  std::uniform_int_distribution<int> dist(l, r);
  int pivot = a[dist(rng)];
  int i = l - 1;
  int j = r + 1;
  while (true) {
    do {
      i++;
    } while (a[i] < pivot);
    do {
      j--;
    } while (a[j] > pivot);
    if (i >= j) {
      return j;
    }
    std::swap(a[i], a[j]);
  }
}

void quickSort(std::vector<int>& a, int l, int r) {
  if (l >= r) {
    return;
  }
  int p = part(a, l, r);
  quickSort(a, l, p);
  quickSort(a, p + 1, r);
}

void introSort(std::vector<int>& a, int l, int r, int lim) {
  int n = r - l + 1;
  if (n <= 1) {
    return;
  }
  if (n < 16) {
    insertionSort(a, l, r);
    return;
  }
  if (lim == 0) {
    heapSort(a, l, r);
    return;
  }
  int p = part(a, l, r);
  introSort(a, l, p, lim - 1);
  introSort(a, p + 1, r, lim - 1);
}

class SortTester {
 private:
  int runs;

 public:
  SortTester(int runs = 5) : runs(runs) {
  }

  int testQuick(std::vector<int>& base) {
    int total = 0;
    int ok = 0;
    for (int r = 0; r < runs; r++) {
      std::vector<int> a = base;
      auto t1 = std::chrono::high_resolution_clock::now();
      quickSort(a, 0, a.size() - 1);
      auto t2 = std::chrono::high_resolution_clock::now();
      int dt = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();
      if (dt < 0) {
        continue;
      }
      total += dt;
      ++ok;
    }
    if (ok == 0) {
      return 0;
    }
    return total / ok;
  }

  int testIntro(std::vector<int>& base) {
    int ok = 0;
    int total = 0;
    int n = base.size();
    int depth = 2 * std::log2(n);
    for (int r = 0; r < runs; r++) {
      std::vector<int> a = base;
      auto t1 = std::chrono::high_resolution_clock::now();
      introSort(a, 0, n - 1, depth);
      auto t2 = std::chrono::high_resolution_clock::now();
      int dt = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();
      if (dt < 0) {
        continue;
      }
      total += dt;
      ++ok;
    }
    if (ok == 0) {
      return 0;
    }
    return total / ok;
  }
};

void runAndSave(const std::string& filename, const std::vector<int>& base, SortTester& tester) {
  std::ofstream out(filename);
  out << "n,quick,intro\n";

  for (int n = 500; n <= 100000; n += 100) {
    std::vector<int> data(base.begin(), base.begin() + n);
    int t_q = tester.testQuick(data);
    int t_i = tester.testIntro(data);
    out << n << "," << t_q << "," << t_i << "\n";
  }
}

int main() {
  ArrayGenerator gen;
  SortTester tester(5);
  runAndSave("quick_random.csv", gen.getRandom(100000), tester);
  runAndSave("quick_reversed.csv", gen.getReversed(100000), tester);
  runAndSave("quick_nearly.csv", gen.getNearlySorted(100000), tester);
  return 0;
}
