#include "Fixed.hpp"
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
 * @brief Construct a new Fixed:: Fixed object, it references another
 * Fixed object
 *
 * @param other The object to be cloned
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
	std::cout << "getRawBits member function called" << std::endl;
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
