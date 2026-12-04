#include "Fixed.hpp"
#include <iostream>

static void	subjectTests(void)
{
	Fixed		a;
	Fixed const	b(Fixed(5.05f) * Fixed(2));

	std::cout << a << std::endl;
	std::cout << ++a << std::endl;
	std::cout << a << std::endl;
	std::cout << a++ << std::endl;
	std::cout << a << std::endl;
	std::cout << b << std::endl;
	std::cout << Fixed::max(a, b) << std::endl;
}

static void	extraTests(void)
{
	Fixed		x(10);
	Fixed		y(2.5f);
	Fixed const	cx(1);
	Fixed const	cy(-1);

	std::cout << "x = " << x << ", y = " << y << std::endl;
	Fixed		sum(x + y);
	Fixed		sub(x - y);
	Fixed		mul(x * y);
	Fixed		div(x / y);

	std::cout << "x + y = " << sum << std::endl;
	std::cout << "x - y = " << sub << std::endl;
	std::cout << "x * y = " << mul << std::endl;
	std::cout << "x / y = " << div << std::endl;
	std::cout << "x > y: " << (x > y) << std::endl;
	std::cout << "x < y: " << (x < y) << std::endl;
	std::cout << "x >= x: " << (x >= x) << std::endl;
	std::cout << "x <= y: " << (x <= y) << std::endl;
	std::cout << "x == x: " << (x == x) << std::endl;
	std::cout << "x != y: " << (x != y) << std::endl;
	std::cout << "--y = " << --y << std::endl;
	Fixed		old(y--);

	std::cout << "y-- returned " << old << ", now y = " << y << std::endl;
	std::cout << "min(x, y) = " << Fixed::min(x, y) << std::endl;
	std::cout << "max(x, y) = " << Fixed::max(x, y) << std::endl;
	std::cout << "min(const) = " << Fixed::min(cx, cy) << std::endl;
	std::cout << "max(const) = " << Fixed::max(cx, cy) << std::endl;
}

int	main(void)
{
	std::cout << "===== Subject tests =====" << std::endl;
	subjectTests();
	std::cout << "===== Extra tests =====" << std::endl;
	extraTests();
	return (0);
}
