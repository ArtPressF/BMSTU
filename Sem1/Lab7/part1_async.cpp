// Часть 1, вариант 2: функция async и шаблон future
#include <iostream>
#include <future>
#include <thread>
#include <vector>
#include <chrono>
#include <cstdlib>
using namespace std;

void sortFun(string name, vector<double>& a, int left, int right)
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
		cout << endl << name;
		this_thread::sleep_for(chrono::milliseconds(10)); // задержку можно убрать
		cout << " " << a[i];
	}
}

int main()
{
	const int N = 10;
	vector<double> a(N);
	for (int i = 0; i < N; i++) a[i] = rand() % 1000 / 10.0;

	future<void> f1(async(launch::async, sortFun, "thread1", ref(a), 0, N / 2));
	future<void> f2(async(launch::async, sortFun, "thread2", ref(a), N / 2, N));
	f1.get(); // ждем завершения
	f2.get();
	future<void> f3(async(launch::async, sortFun, "thread3", ref(a), 0, N));
	f3.get();
	cout << endl << "Главный поток: работа окончена" << endl;
}
