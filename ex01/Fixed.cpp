#include "Fixed.hpp"
#include <cmath>
#include <iostream>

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
Fixed::Fixed(const float f) : _value(static_cast<int>(roundf(f * (1 << _fractionalBits))))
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
		_value = other.getRawBits();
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
