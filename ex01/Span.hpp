#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <limits>

class Span {
private:
	unsigned int		_maxSize;
	std::vector<int>	_numbers;

public:
	Span(unsigned int N);
	Span(Span const &other);
	Span &operator=(Span const &other);
	~Span();

	void addNumber(int n);
	int shortestSpan() const;
	int longestSpan() const;

	void addRange(std::vector<int>::iterator begin, std::vector<int>::iterator end);

	unsigned int size() const;
};

#endif
