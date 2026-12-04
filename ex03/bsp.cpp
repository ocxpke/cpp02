#include "Point.hpp"

/**
 * @brief 2D cross product of the vectors ab and ap. Its sign tells
 * on which side of the line ab the point p is
 *
 * @note
 * positive -> p is on the left of ab
 * negative -> p is on the right of ab
 * zero     -> p is on the line ab
 *
 * @param a Start of the line
 * @param b End of the line
 * @param p Point to check
 * @return Fixed The cross product, only its sign matters
 */
static Fixed	cross(Point const &a, Point const &b, Point const &p)
{
	return ((b.getX() - a.getX()) * (p.getY() - a.getY())
		- (b.getY() - a.getY()) * (p.getX() - a.getX()));
}

/**
 * @brief Checks if a point is inside the triangle abc
 *
 * @note The edges are checked in order (a->b, b->c, c->a), going
 * around the triangle. This way the inside is always on the same
 * side of the three edges, so the point is inside only if the
 * three cross products have the same sign.
 *
 * @param a First vertex of the triangle
 * @param b Second vertex of the triangle
 * @param c Third vertex of the triangle
 * @param point Point to check
 * @return true If the point is strictly inside the triangle
 * @return false If it is outside, on an edge or on a vertex
 */
bool	bsp(Point const a, Point const b, Point const c, Point const point)
{
	Fixed	zero;
	Fixed	d1;
	Fixed	d2;
	Fixed	d3;

	d1 = cross(a, b, point);
	d2 = cross(b, c, point);
	d3 = cross(c, a, point);
	/* A zero means the point is on an edge or a vertex */
	if (d1 == zero || d2 == zero || d3 == zero)
		return (false);
	/* Inside if the three signs are the same */
	return ((d1 > zero && d2 > zero && d3 > zero)
		|| (d1 < zero && d2 < zero && d3 < zero));
}
