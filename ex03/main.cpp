#include "Point.hpp"
#include <iostream>
#include <string>

static int	g_ok = 0;
static int	g_ko = 0;

static void	test(const std::string &name, Point const &a, Point const &b,
				Point const &c, Point const &p, bool expected)
{
	bool	result;

	result = bsp(a, b, c, p);
	if (result == expected)
	{
		std::cout << "[OK] ";
		g_ok++;
	}
	else
	{
		std::cout << "[KO] ";
		g_ko++;
	}
	std::cout << name << " (" << p.getX() << ", " << p.getY() << ") -> "
			  << (result ? "inside" : "outside") << std::endl;
}

int	main(void)
{
	Point const	a(0.0f, 0.0f);
	Point const	b(10.0f, 0.0f);
	Point const	c(0.0f, 10.0f);

	std::cout << "Triangle (0, 0) (10, 0) (0, 10)" << std::endl;
	test("inside", a, b, c, Point(1.0f, 1.0f), true);
	test("inside near edge", a, b, c, Point(4.9f, 4.9f), true);
	test("inside decimals", a, b, c, Point(0.5f, 0.5f), true);
	test("outside", a, b, c, Point(10.0f, 10.0f), false);
	test("outside negative", a, b, c, Point(-1.0f, 2.0f), false);
	test("vertex", a, b, c, Point(0.0f, 0.0f), false);
	test("vertex", a, b, c, Point(10.0f, 0.0f), false);
	test("on edge", a, b, c, Point(5.0f, 0.0f), false);
	test("on hypotenuse", a, b, c, Point(5.0f, 5.0f), false);
	test("same vertices other order", c, b, a, Point(1.0f, 1.0f), true);

	std::cout << "Degenerate triangle (all points in a line)" << std::endl;
	test("line", Point(0.0f, 0.0f), Point(5.0f, 5.0f), Point(10.0f, 10.0f),
		Point(2.0f, 2.0f), false);

	std::cout << "Point class" << std::endl;
	Point	p1(3.5f, -2.25f);
	Point	p2(p1);
	Point	p3;

	std::cout << "p1 = (" << p1.getX() << ", " << p1.getY() << ")" << std::endl;
	std::cout << "p2 (copy of p1) = (" << p2.getX() << ", " << p2.getY()
			  << ")" << std::endl;
	std::cout << "p3 (default) = (" << p3.getX() << ", " << p3.getY()
			  << ")" << std::endl;

	std::cout << "OK: " << g_ok << "  KO: " << g_ko << std::endl;
	return (0);
}
