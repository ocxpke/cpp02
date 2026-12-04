#include "Point.hpp"

/**
 * @brief Default constructor, the point is (0, 0)
 */
Point::Point(void) : _x(0), _y(0)
{
}

/**
 * @brief Constructor with coordinates
 *
 * @param x Coordinate x
 * @param y Coordinate y
 */
Point::Point(const float x, const float y) : _x(x), _y(y)
{
}

/**
 * @brief Copy constructor, creates a new point with the same
 * coordinates as other
 *
 * @note It can't reuse operator= like Fixed does, because _x and _y
 * are const: the copy must be done in the initialization list,
 * calling the copy constructor of Fixed
 *
 * @param other The point to be copied
 */
Point::Point(const Point &other) : _x(other._x), _y(other._y)
{
}

/**
 * @brief Assignment operator, it can't copy anything
 *
 * @note _x and _y are const, so they can't be modified after the
 * point is created. It only exists because the Orthodox Canonical
 * Form requires it.
 *
 * @param other Point that would be copied
 * @return Point& Reference to this object, unchanged
 */
Point	&Point::operator=(const Point &other)
{
	(void)other;
	return (*this);
}

/**
 * @brief Destroy the Point:: Point object
 *
 */
Point::~Point(void)
{
}

/**
 * @brief Getter of x
 */
const Fixed	&Point::getX(void) const
{
	return (_x);
}

/**
 * @brief Getter of y
 */
const Fixed	&Point::getY(void) const
{
	return (_y);
}
