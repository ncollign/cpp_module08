#include <iostream>
#include <list>
#include "MutantStack.hpp"

static void sep(const char* t){ std::cout << "\n==== " << t << " ====\n"; }

int main() {
	sep("From subject");
	{
		MutantStack<int> mstack;
		mstack.push(5);
		mstack.push(17);
		std::cout << mstack.top() << std::endl; // 17
		mstack.pop();
		std::cout << mstack.size() << std::endl; // 1
		mstack.push(3);
		mstack.push(5);
		mstack.push(737);
		mstack.push(0);

		MutantStack<int>::iterator it = mstack.begin();
		MutantStack<int>::iterator ite = mstack.end();
		while (it != ite) {
			std::cout << *it << " ";
			++it;
		}
		std::cout << std::endl;

		// compatibilité avec std::stack
		std::stack<int> s(mstack);
		std::cout << "stack.top=" << s.top() << ", size=" << s.size() << std::endl;
	}

	sep("Const / copy / reverse");
	{
		MutantStack<std::string> ms;
		ms.push("hello"); ms.push("world"); ms.push("42");

		const MutantStack<std::string> cms = ms; // test const
		for (MutantStack<std::string>::const_iterator it = cms.begin(); it != cms.end(); ++it)
			std::cout << *it << " ";
		std::cout << std::endl;

		MutantStack<std::string> copy(ms); // copy ctor
		for (MutantStack<std::string>::reverse_iterator rit = copy.rbegin(); rit != copy.rend(); ++rit)
			std::cout << *rit << " ";
		std::cout << std::endl;
	}

	sep("Custom underlying container (list)");
	{
		MutantStack<int, std::list<int> > ms; // fonctionne aussi avec list/deque
		for (int i = 1; i <= 5; ++i) ms.push(i*10);
		for (MutantStack<int, std::list<int> >::iterator it = ms.begin(); it != ms.end(); ++it)
			std::cout << *it << " ";
		std::cout << "\nsize=" << ms.size() << ", top=" << ms.top() << std::endl;
	}

	std::cout << "\nAll tests done.\n";
	return 0;
}
