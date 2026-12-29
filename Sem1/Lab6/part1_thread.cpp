// Часть 1, вариант 1: класс thread
#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <cstdlib>
using namespace std;

// Одна потоковая функция для всех трех потоков:
// сортирует часть массива [left, right) методом прямого выбора и печатает эту часть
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
	for (int i = 0; i < N; i++) a[i] = rand() % 1000 / 10.0; // заполнение ГПСЧ

	thread th1(sortFun, "thread1", ref(a), 0, N / 2);  // первая половина
	thread th2(sortFun, "thread2", ref(a), N / 2, N);  // вторая половина
	th1.join();
	th2.join();
	thread th3(sortFun, "thread3", ref(a), 0, N);      // весь массив
	th3.join();
	cout << endl << "Главный поток: работа окончена" << endl;
}
