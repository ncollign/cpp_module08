#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include "easyfind.hpp"

static void test_vector() {
	std::vector<int> v;
	for (int i = 0; i < 5; ++i)
		v.push_back(i * 10);

	std::vector<int>::iterator it = easyfind(v, 20);
	std::cout << "[vector] found: " << *it << "\n";

	try {
		easyfind(v, 99);
	} catch (const std::exception &e) {
		std::cout << "[vector] " << e.what() << "\n";
	}
}

static void test_list_const() {
	std::list<int> lst;
	lst.push_back(-1);
	lst.push_back(-2);
	lst.push_back(-3);

	const std::list<int> &clst = lst;
	std::list<int>::const_iterator it = easyfind(clst, -2);
	std::cout << "[list const] found: " << *it << "\n";
}

static void test_deque() {
	std::deque<int> dq;
	dq.push_back(7);
	dq.push_back(7);
	dq.push_back(42);
	dq.push_back(7);

	std::deque<int>::iterator it = easyfind(dq, 7);
	std::cout << "[deque] first 7 at index: " << (it - dq.begin()) << "\n";
}

int main() {
	test_vector();
	test_list_const();
	test_deque();
	return 0;
}
