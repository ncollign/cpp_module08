#ifndef MUTANTSTACK_HPP
#define MUTANTSTACK_HPP

#include <stack>
#include <deque> // container par défaut de std::stack

template <typename T, class Container = std::deque<T> >
class MutantStack : public std::stack<T, Container> {
public:
	// canonique
	MutantStack();
	MutantStack(MutantStack const &other);
	MutantStack &operator=(MutantStack const &other);
	~MutantStack();

	// aliases d'itérateurs depuis le container sous-jacent
	typedef typename std::stack<T, Container>::container_type::iterator                iterator;
	typedef typename std::stack<T, Container>::container_type::const_iterator          const_iterator;
	typedef typename std::stack<T, Container>::container_type::reverse_iterator        reverse_iterator;
	typedef typename std::stack<T, Container>::container_type::const_reverse_iterator  const_reverse_iterator;

	// itérateurs avant
	iterator begin();
	iterator end();
	const_iterator begin() const;
	const_iterator end() const;

	// itérateurs inverses
	reverse_iterator rbegin();
	reverse_iterator rend();
	const_reverse_iterator rbegin() const;
	const_reverse_iterator rend() const;
};

#include "MutantStack.tpp"
#endif
