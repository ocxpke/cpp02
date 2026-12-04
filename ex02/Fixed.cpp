#include "Fixed.hpp"
#include <iostream>
#include <cmath>

/**
 * @brief Construct a new Fixed:: Fixed object
 *
 */
Fixed::Fixed(void) : _value(0)
{
	std::cout << "Default constructor called" << std::endl;
}

/**
 * @brief Construct a new Fixed:: Fixed object
 *
 * @note We multiply by 256 because the last 8 bits are the fractional part (2⁸ == 256)
 *
 * @param n Integer to convert
 */
Fixed::Fixed(const int n) : _value(n << _fractionalBits)
{
	std::cout << "Int constructor called" << std::endl;
}

/**
 * @brief Construct a new Fixed:: Fixed object
 *
 * @note We multiply by 256 because the last 8 bits are the fractional part (2⁸ == 256) and then cast to int
 * @param f Float to convert
 */
Fixed::Fixed(const float f)
	: _value(static_cast<int>(roundf(f * (1 << _fractionalBits))))
{
	std::cout << "Float constructor called" << std::endl;
}

/**
 * @brief Construct a new Fixed:: Fixed object
 *
 * @param other
 */
Fixed::Fixed(const Fixed &other)
{
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}

/**
 * @brief Assignment operator for our fixed objects
 *
 * @note This function gets called when a fixed object uses '=', and that object is already created
 *
 * @param other Fixed passed by reference and const for not being modified
 * @return Fixed& A reference of the object, not a copy or pointer
 */
Fixed	&Fixed::operator=(const Fixed &other)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
		_value = other._value;
	/* This allows us to chain operations, because we return an object reference, not the pointer*/
	return (*this);
}

/**
 * @brief Destroy the Fixed:: Fixed object
 *
 */
Fixed::~Fixed(void)
{
	std::cout << "Destructor called" << std::endl;
}

/**
 * @brief Greater than operator
 *
 * @note We compare the raw values directly, both are multiplied
 * by 256 so the order is the same as with the real numbers
 *
 * @param other Fixed to compare with
 * @return true If this is greater than other
 * @return false If not
 */
bool	Fixed::operator>(const Fixed &other) const
{
	return (_value > other._value);
}

/**
 * @brief Less than operator
 *
 * @param other Fixed to compare with
 * @return true If this is less than other
 * @return false If not
 */
bool	Fixed::operator<(const Fixed &other) const
{
	return (_value < other._value);
}

/**
 * @brief Greater than or equal operator
 *
 * @param other Fixed to compare with
 * @return true If this is greater than or equal to other
 * @return false If not
 */
bool	Fixed::operator>=(const Fixed &other) const
{
	return (_value >= other._value);
}

/**
 * @brief Less than or equal operator
 *
 * @param other Fixed to compare with
 * @return true If this is less than or equal to other
 * @return false If not
 */
bool	Fixed::operator<=(const Fixed &other) const
{
	return (_value <= other._value);
}

/**
 * @brief Equality operator, not to be confused with the
 * assignment operator (=)
 *
 * @param other Fixed to compare with
 * @return true If both have the same value
 * @return false If not
 */
bool	Fixed::operator==(const Fixed &other) const
{
	return (_value == other._value);
}

/**
 * @brief Not equal operator
 *
 * @param other Fixed to compare with
 * @return true If they have different values
 * @return false If they have the same value
 */
bool	Fixed::operator!=(const Fixed &other) const
{
	return (_value != other._value);
}

/**
 * @brief Addition operator, returns a new Fixed with the sum
 *
 * @note We add the raw values directly: both are multiplied by 256,
 * so the result is already multiplied by 256 too
 *
 * @param other Fixed to add
 * @return Fixed New object with the result
 */
Fixed	Fixed::operator+(const Fixed &other) const
{
	Fixed	result;

	result.setRawBits(_value + other._value);
	return (result);
}

/**
 * @brief Subtraction operator, returns a new Fixed with the difference
 *
 * @note Same as the addition, the raw values can be subtracted directly
 *
 * @param other Fixed to subtract
 * @return Fixed New object with the result
 */
Fixed	Fixed::operator-(const Fixed &other) const
{
	Fixed	result;

	result.setRawBits(_value - other._value);
	return (result);
}

/**
 * @brief Multiplication operator, returns a new Fixed with the product
 *
 * @note It can't be done with the raw values: (a*256)*(b*256) has an
 * extra 256 and can overflow the int. We use floats and the float
 * constructor converts the result back
 *
 * @param other Fixed to multiply by
 * @return Fixed New object with the result
 */
Fixed	Fixed::operator*(const Fixed &other) const
{
	return (Fixed(toFloat() * other.toFloat()));
}

/**
 * @brief Division operator, returns a new Fixed with the quotient
 *
 * @note Same as the multiplication, done with floats. Dividing by 0
 * is undefined, the subject allows the program to crash
 *
 * @param other Fixed to divide by
 * @return Fixed New object with the result
 */
Fixed	Fixed::operator/(const Fixed &other) const
{
	return (Fixed(toFloat() / other.toFloat()));
}

/**
 * @brief Pre-increment operator (++a), adds the smallest
 * representable value (1/256) and returns the object
 *
 * @note _value++ adds 1 to the raw value, which is 1/256 = 0.00390625
 * in the real number
 *
 * @return Fixed& Reference to this object, already incremented
 */
Fixed	&Fixed::operator++(void)
{
	_value++;
	return (*this);
}

/**
 * @brief Post-increment operator (a++), adds 1/256 but returns
 * the value it had before
 *
 * @note The int parameter is not used, it only exists so C++ can
 * tell it apart from the pre-increment. It returns a copy, not a
 * reference, because old is a local variable destroyed at the end
 *
 * @return Fixed Copy of the object before the increment
 */
Fixed	Fixed::operator++(int)
{
	Fixed	old(*this);

	_value++;
	return (old);
}

/**
 * @brief Pre-decrement operator (--a), subtracts 1/256 and
 * returns the object
 *
 * @return Fixed& Reference to this object, already decremented
 */
Fixed	&Fixed::operator--(void)
{
	_value--;
	return (*this);
}

/**
 * @brief Post-decrement operator (a--), subtracts 1/256 but
 * returns the value it had before
 *
 * @note The int parameter is not used, it only exists so C++ can
 * tell it apart from the pre-increment. It returns a copy, not a
 * reference, because old is a local variable destroyed at the end
 *
 * @return Fixed Copy of the object before the decrement
 */
Fixed	Fixed::operator--(int)
{
	Fixed	old(*this);

	_value--;
	return (old);
}

/**
 * @brief Returns the smallest of two Fixed
 *
 * @note It is static because it compares two parameters, not this.
 * It returns a reference to the same object, not a copy
 *
 * @param a First Fixed
 * @param b Second Fixed
 * @return Fixed& Reference to the smallest one (b if they are equal)
 */
Fixed	&Fixed::min(Fixed &a, Fixed &b)
{
	if (a < b)
		return (a);
	return (b);
}

/**
 * @brief Returns the smallest of two const Fixed
 *
 * @note Needed for const objects: they can't be passed to the non
 * const version, and the result must be const so it can't be modified
 *
 * @param a First Fixed
 * @param b Second Fixed
 * @return const Fixed& Reference to the smallest one
 */
const Fixed	&Fixed::min(const Fixed &a, const Fixed &b)
{
	if (a < b)
		return (a);
	return (b);
}

/**
 * @brief Returns the greatest of two Fixed
 *
 * @param a First Fixed
 * @param b Second Fixed
 * @return Fixed& Reference to the greatest one (b if they are equal)
 */

Fixed	&Fixed::max(Fixed &a, Fixed &b)
{
	if (a > b)
		return (a);
	return (b);
}

/**
 * @brief Returns the greatest of two const Fixed
 *
 * @note Used in the subject main, because b is const
 *
 * @param a First Fixed
 * @param b Second Fixed
 * @return const Fixed& Reference to the greatest one
 */
const Fixed	&Fixed::max(const Fixed &a, const Fixed &b)
{
	if (a > b)
		return (a);
	return (b);
}

/**
 * @brief Getter for _value
 *
 * @return int
 */
int	Fixed::getRawBits(void) const
{
	return (_value);
}

/**
 * @brief Setter for _value
 *
 * @param raw New value of _value
 */
void	Fixed::setRawBits(int const raw)
{
	_value = raw;
}

/**
 * @brief We return the float representation of the bits stored
 *
 * @note We cast it again to float and undo the 256 multiplication
 *
 * @return float The number in float
 */
float	Fixed::toFloat(void) const
{
	return (static_cast<float>(_value) / (1 << _fractionalBits));
}

/**
 * @brief We return the integer representation of the bits stored
 *
 * @note We undo the 256 multiplication
 *
 * @return int The number in int
 */
int	Fixed::toInt(void) const
{
	return (_value >> _fractionalBits);
}

/**
 * @brief Insertion operator, writes the float representation
 * of a Fixed in the output stream
 *
 * @note It returns out so calls can be chained
 * (std::cout << a << b)
 *
 * @param out Output stream to write in
 * @param fixed Fixed to print
 * @return std::ostream& The same stream
 */
std::ostream	&operator<<(std::ostream &out, const Fixed &fixed)
{
	out << fixed.toFloat();
	return (out);
}
