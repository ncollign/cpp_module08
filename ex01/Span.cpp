#include "Span.hpp"

Span::Span(unsigned int N) : _maxSize(N) {}

Span::Span(Span const &other) {
	*this = other;
}

Span &Span::operator=(Span const &other) {
	if (this != &other) {
		this->_maxSize = other._maxSize;
		this->_numbers = other._numbers;
	}
	return *this;
}

Span::~Span() {}

void Span::addNumber(int n) {
	if (_numbers.size() >= _maxSize)
		throw std::runtime_error("Span is full");
	_numbers.push_back(n);
}

int Span::shortestSpan() const {
	if (_numbers.size() < 2)
		throw std::runtime_error("Not enough numbers to find a span");

	std::vector<int> sorted = _numbers;
	std::sort(sorted.begin(), sorted.end());

	long long best = std::numeric_limits<long long>::max();
	for (size_t i = 1; i < sorted.size(); ++i) {
		long long d = static_cast<long long>(sorted[i]) - static_cast<long long>(sorted[i - 1]);
		if (d < 0) d = -d;
		if (d < best) best = d;
	}
	if (best > std::numeric_limits<int>::max())
		throw std::overflow_error("Shortest span exceeds int range");
	return static_cast<int>(best);
}

int Span::longestSpan() const {
	if (_numbers.size() < 2)
		throw std::runtime_error("Not enough numbers to find a span");

	std::vector<int>::const_iterator itMin = std::min_element(_numbers.begin(), _numbers.end());
	std::vector<int>::const_iterator itMax = std::max_element(_numbers.begin(), _numbers.end());

	long long diff = static_cast<long long>(*itMax) - static_cast<long long>(*itMin);
	if (diff > std::numeric_limits<int>::max())
		throw std::overflow_error("Span exceeds int range");
	return static_cast<int>(diff);
}

void Span::addRange(std::vector<int>::iterator begin, std::vector<int>::iterator end) {
	std::size_t toAdd = static_cast<std::size_t>(std::distance(begin, end));
	if (_numbers.size() + toAdd > _maxSize)
		throw std::runtime_error("Span capacity exceeded");
	_numbers.insert(_numbers.end(), begin, end);
}

unsigned int Span::size() const {
	return _numbers.size();
}
