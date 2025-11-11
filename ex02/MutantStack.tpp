// Définitions des templates

template <typename T, class Container>
MutantStack<T, Container>::MutantStack() : std::stack<T, Container>() {}

template <typename T, class Container>
MutantStack<T, Container>::MutantStack(MutantStack const &other)
: std::stack<T, Container>(other) {}

template <typename T, class Container>
MutantStack<T, Container> &
MutantStack<T, Container>::operator=(MutantStack const &other) {
	if (this != &other)
		std::stack<T, Container>::operator=(other);
	return *this;
}

template <typename T, class Container>
MutantStack<T, Container>::~MutantStack() {}

// Iterators
template <typename T, class Container>
typename MutantStack<T, Container>::iterator
MutantStack<T, Container>::begin() {
	return this->c.begin();
}

template <typename T, class Container>
typename MutantStack<T, Container>::iterator
MutantStack<T, Container>::end() {
	return this->c.end();
}

template <typename T, class Container>
typename MutantStack<T, Container>::const_iterator
MutantStack<T, Container>::begin() const {
	return this->c.begin();
}

template <typename T, class Container>
typename MutantStack<T, Container>::const_iterator
MutantStack<T, Container>::end() const {
	return this->c.end();
}

// Reverse iterators
template <typename T, class Container>
typename MutantStack<T, Container>::reverse_iterator
MutantStack<T, Container>::rbegin() {
	return this->c.rbegin();
}

template <typename T, class Container>
typename MutantStack<T, Container>::reverse_iterator
MutantStack<T, Container>::rend() {
	return this->c.rend();
}

template <typename T, class Container>
typename MutantStack<T, Container>::const_reverse_iterator
MutantStack<T, Container>::rbegin() const {
	return this->c.rbegin();
}

template <typename T, class Container>
typename MutantStack<T, Container>::const_reverse_iterator
MutantStack<T, Container>::rend() const {
	return this->c.rend();
}
