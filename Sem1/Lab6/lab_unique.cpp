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
class MyUnique
{
	T* p = nullptr;
public:
	MyUnique(T* p) : p(p) {}
	~MyUnique() { delete p; }

	MyUnique(const MyUnique&) = delete;
	MyUnique& operator=(const MyUnique&) = delete;

	MyUnique(MyUnique&& other)
	{
		p = other.p;
		other.p = nullptr;
	}
	MyUnique& operator=(MyUnique&& other)
	{
		if (this != &other)
		{
			delete p;
			p = other.p;
			other.p = nullptr;
		}
		return *this;
	}

	T* get() const { return p; }
	T& operator*() { return *p; }
	T* operator->() { return p; }
};

template<class T, class... Args>
MyUnique<T> Make_MyUnique(Args&&... args)
{
	return MyUnique<T>(new T(forward<Args>(args)...));
}

int main()
{
	MyUnique<int> a(new int(5));
	cout << *a << endl;
	*a = 10;
	cout << *a << " " << a.get() << endl;

	auto p1 = Make_MyUnique<MyPoint>(1, 2);
	p1->print();
	(*p1).print();

	// MyUnique<MyPoint> p2 = p1;   // так нельзя, копирование запрещено

	MyUnique<MyPoint> p2(move(p1));
	cout << "p1: " << p1.get() << endl;
	p2->print();

	auto p3 = Make_MyUnique<MyPoint>(3, 4);
	p3 = move(p2);
	cout << "p2: " << p2.get() << endl;
	p3->print();
}
