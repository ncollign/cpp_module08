// main.cpp
#include <iostream>
#include <vector>
#include <cstdlib>   // rand, srand
#include <ctime>     // time
#include <limits>    // numeric_limits
#include "Span.hpp"

static void sep(const char* title) {
	std::cout << "\n==== " << title << " ====\n";
}

int main() {
	std::cout << std::boolalpha;
	srand(42); // seed fixe pour des tests reproductibles

	// 1) Cas de base (du sujet)
	sep("Basic sample (from subject)");
	try {
		Span sp(5);
		sp.addNumber(6);
		sp.addNumber(3);
		sp.addNumber(17);
		sp.addNumber(9);
		sp.addNumber(11);
		std::cout << "Shortest: " << sp.shortestSpan() << "\n"; // attendu: 2
		std::cout << "Longest : " << sp.longestSpan()  << "\n"; // attendu: 14
	} catch (std::exception &e) { std::cout << "EXC: " << e.what() << "\n"; }

	// 2) Exceptions: pas assez d'éléments
	sep("Exceptions: not enough numbers");
	try {
		Span s(2);
		s.addNumber(1);
		std::cout << s.shortestSpan() << "\n"; // doit throw
	} catch (std::exception &e) { std::cout << "OK -> " << e.what() << "\n"; }

	// 3) Exceptions: capacity full
	sep("Exceptions: capacity full");
	try {
		Span s(2);
		s.addNumber(10);
		s.addNumber(20);
		s.addNumber(30); // doit throw
		std::cout << "ERR: should not print\n";
	} catch (std::exception &e) { std::cout << "OK -> " << e.what() << "\n"; }

	// 4) Doublons (shortest = 0)
	sep("Duplicates -> shortest=0");
	try {
		Span s(4);
		s.addNumber(42);
		s.addNumber(7);
		s.addNumber(42);
		s.addNumber(1000);
		std::cout << "Shortest: " << s.shortestSpan() << "\n"; // 0
		std::cout << "Longest : " << s.longestSpan()  << "\n"; // 1000-7=993
	} catch (std::exception &e) { std::cout << "EXC: " << e.what() << "\n"; }

	// 5) Valeurs négatives / mélangées
	sep("Negatives and mixed values");
	try {
		Span s(6);
		int vals[6] = {-10, -5, 0, 5, 20, -3};
		for (int i = 0; i < 6; ++i) s.addNumber(vals[i]);
		std::cout << "Shortest: " << s.shortestSpan() << "\n";
		std::cout << "Longest : " << s.longestSpan()  << "\n";
	} catch (std::exception &e) { std::cout << "EXC: " << e.what() << "\n"; }

	// 6) addRange avec vector
	sep("addRange with std::vector<int>");
	try {
		std::vector<int> v;
		for (int i = 0; i < 10; ++i) v.push_back(i * 3); // 0,3,6,9...
		Span s(15);
		s.addNumber(100);
		s.addRange(v.begin(), v.end());
		std::cout << "size=" << s.size()
		          << ", Shortest=" << s.shortestSpan()
		          << ", Longest="  << s.longestSpan() << "\n";
	} catch (std::exception &e) { std::cout << "EXC: " << e.what() << "\n"; }

	// 7) addRange -> dépassement capacité
	sep("addRange overflow");
	try {
		std::vector<int> v(8, 1); // 8 x 1
		Span s(5);
		s.addNumber(0);
		s.addRange(v.begin(), v.end()); // doit throw
		std::cout << "ERR: should not print\n";
	} catch (std::exception &e) { std::cout << "OK -> " << e.what() << "\n"; }

	// 8) Gros volume (performance simple + span attendu)
	sep("Large dataset (10k random ints)");
	try {
		const int N = 10000;
		Span s(N);
		for (int i = 0; i < N; ++i) s.addNumber(rand());
		// On ne vérifie pas une valeur précise, on s'assure juste que ça calcule
		std::cout << "Shortest: " << s.shortestSpan() << "\n";
		std::cout << "Longest : " << s.longestSpan()  << "\n";
	} catch (std::exception &e) { std::cout << "EXC: " << e.what() << "\n"; }

	// 9) Extrêmes (test overflow protégé par cast long dans tes méthodes)
	sep("Extreme values (INT_MIN, INT_MAX)");
	try {
		Span s(3);
		s.addNumber(std::numeric_limits<int>::min());
		s.addNumber(0);
		s.addNumber(std::numeric_limits<int>::max());
		std::cout << "Shortest: " << s.shortestSpan() << "\n"; // souvent 0 ou proche si doublon
		std::cout << "Longest : " << s.longestSpan()  << "\n"; // ~ INT_MAX - INT_MIN
	} catch (std::exception &e) { std::cout << "EXC: " << e.what() << "\n"; }

	// 10) Copie / assignation (deep copy logique sur vector)
	sep("Copy and assignment");
	try {
		Span a(5);
		int vals[5] = {1, 4, 9, 16, 25};
		for (int i = 0; i < 5; ++i) a.addNumber(vals[i]);

		Span b = a;        // copy ctor
		Span c(5); c = a;  // operator=
		std::cout << "a.Shortest=" << a.shortestSpan() << ", a.Longest=" << a.longestSpan() << "\n";
		std::cout << "b.Shortest=" << b.shortestSpan() << ", b.Longest=" << b.longestSpan() << "\n";
		std::cout << "c.Shortest=" << c.shortestSpan() << ", c.Longest=" << c.longestSpan() << "\n";
	} catch (std::exception &e) { std::cout << "EXC: " << e.what() << "\n"; }

	// 11) const-correctness (appeler les méthodes const sur un Span const)
	sep("Const-correctness");
	try {
		Span s(4);
		s.addNumber(2);
		s.addNumber(8);
		s.addNumber(3);
		s.addNumber(12);
		const Span cs = s; // copie const
		std::cout << "cs.Shortest=" << cs.shortestSpan() << ", cs.Longest=" << cs.longestSpan() << "\n";
	} catch (std::exception &e) { std::cout << "EXC: " << e.what() << "\n"; }

	std::cout << "\nAll tests done.\n";
	return 0;
}
