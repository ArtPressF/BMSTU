#include <iostream>
#include <utility>
using namespace std;

class MyPoint
{
	int x, y;
public:
	MyPoint(int x, int y) : x(x), y(y)
	{
		cout << "MyPoint " << x << " " << y << endl;
	}
	~MyPoint()
	{
		cout << "~MyPoint " << x << " " << y << endl;
	}
	void print()
	{
		cout << "x=" << x << " y=" << y << endl;
	}
};

template<class T>
class MyShared
{
	T* p = nullptr;
	int* count = nullptr;

	void release()
	{
		if (count != nullptr)
		{
			(*count)--;
			if (*count == 0)
			{
				delete p;
				delete count;
			}
		}
	}
public:
	MyShared(T* p) : p(p), count(new int(1)) {}
	~MyShared() { release(); }

	MyShared(const MyShared& other)
	{
		p = other.p;
		count = other.count;
		if (count != nullptr) (*count)++;
	}
	MyShared& operator=(const MyShared& other)
	{
		if (this != &other)
		{
			release();
			p = other.p;
			count = other.count;
			if (count != nullptr) (*count)++;
		}
		return *this;
	}

	MyShared(MyShared&& other)
	{
		p = other.p;
		count = other.count;
		other.p = nullptr;
		other.count = nullptr;
	}
	MyShared& operator=(MyShared&& other)
	{
		if (this != &other)
		{
			release();
			p = other.p;
			count = other.count;
			other.p = nullptr;
			other.count = nullptr;
		}
		return *this;
	}

	T* get() const { return p; }
	T& operator*() { return *p; }
	T* operator->() { return p; }
	int use_count() const
	{
		if (count == nullptr) return 0;
		return *count;
	}
};

template<class T, class... Args>
MyShared<T> Make_MyShared(Args&&... args)
{
	return MyShared<T>(new T(forward<Args>(args)...));
}

int main()
{
	MyShared<int> a(new int(5));
	cout << *a << " " << a.use_count() << endl;
	*a = 10;
	cout << *a << " " << a.get() << endl;

	auto p1 = Make_MyShared<MyPoint>(1, 2);
	p1->print();
	(*p1).print();
	cout << "count: " << p1.use_count() << endl;

	MyShared<MyPoint> p2(p1);          // копирование
	cout << "count: " << p1.use_count() << endl;

	auto p3 = Make_MyShared<MyPoint>(3, 4);
	p3 = p1;                           // присваивание копированием
	cout << "count: " << p1.use_count() << endl;

	MyShared<MyPoint> p4(move(p2));    // перемещение
	cout << "p2: " << p2.get() << endl;
	cout << "count: " << p4.use_count() << endl;

	auto p5 = Make_MyShared<MyPoint>(5, 6);
	p5 = move(p4);                     // присваивание перемещением
	cout << "p4: " << p4.get() << endl;
	cout << "count: " << p5.use_count() << endl;
}
