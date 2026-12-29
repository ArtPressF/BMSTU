// Часть 2: синхронизация (mutex, lock_guard, condition_variable)
#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <cstdlib>
using namespace std;

mutex mutPrint;                 // для печати
mutex mutCV;                    // для условной переменной
condition_variable con_var;
vector<string> finished;        // имена потоков, которые завершились

// useGuard = false: печать через mutex (lock/unlock)
// useGuard = true : печать через блокировку lock_guard
void sortFun(string name, vector<double>& a, int left, int right, bool useGuard)
{
	for (int i = left; i < right - 1; i++)
	{
		int min = i;
		for (int j = i + 1; j < right; j++)
			if (a[j] < a[min]) min = j;
		swap(a[i], a[min]);
	}
	for (int i = left; i < right; i++)
	{
		if (useGuard)
		{
			lock_guard<mutex> lock(mutPrint);
			cout << endl << name;
			this_thread::sleep_for(chrono::milliseconds(10));
			cout << " " << a[i];
		}
		else
		{
			mutPrint.lock();
			cout << endl << name;
			this_thread::sleep_for(chrono::milliseconds(10));
			cout << " " << a[i];
			mutPrint.unlock();
		}
	}
	// Оповещаем главный поток о завершении
	{
		lock_guard<mutex> lock(mutCV);
		finished.push_back(name);
	}
	con_var.notify_one();
}

// Главный поток ждет оповещения от count потоков
void waitThreads(int count)
{
	for (int k = 0; k < count; k++)
	{
		unique_lock<mutex> lock(mutCV);
		while (finished.empty()) con_var.wait(lock);
		string name = finished.back();
		finished.pop_back();
		lock.unlock();
		lock_guard<mutex> lockPrint(mutPrint); // печать главного потока тоже защищена
		cout << endl << "Главный поток: получено оповещение от " << name;
	}
}

void run(bool useGuard)
{
	const int N = 10;
	vector<double> a(N);
	for (int i = 0; i < N; i++) a[i] = rand() % 1000 / 10.0;

	thread th1(sortFun, "thread1", ref(a), 0, N / 2, useGuard);
	thread th2(sortFun, "thread2", ref(a), N / 2, N, useGuard);
	waitThreads(2);                 // ждем первые два потока
	thread th3(sortFun, "thread3", ref(a), 0, N, useGuard);
	waitThreads(1);                 // ждем третий поток
	th1.join();
	th2.join();
	th3.join();
	cout << endl << "Главный поток: работа окончена" << endl;
}

int main()
{
	cout << "=== mutex ===";
	run(false);
	cout << "=== lock_guard ===";
	run(true);
}
