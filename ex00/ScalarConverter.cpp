#include "ScalarConverter.hpp"

#include <string>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <limits>

ScalarConverter::ScalarConverter()
{

}

ScalarConverter::ScalarConverter(ScalarConverter const & src)
{
    (void)src;
}

ScalarConverter & ScalarConverter::operator=(ScalarConverter const & rhs)
{
    (void)rhs;
    return *this;
}

ScalarConverter::~ScalarConverter()
{

}

static bool  isPseudoLiteral(std::string const & number)
{
    const std::string  PseudoLiterals[6] = { "-inf", "+inf", "-inff", "+inff", "nanf", "nan"};

    for(int i = 0; i < 6; i++)
    {
        if (PseudoLiterals[i] == number)
            return true;
    }
    return false;
}

static  bool isChar(std::string const & s)
{
    if (s.length() != 1)
        return false;
    return !std::isdigit(static_cast<unsigned char>(s[0])); // evita comportamientos indefinidos en caracteres no ASCII
}

static size_t skipSign(std::string const & s)
{
    if (!s.empty() && (s[0] == '+' || s[0] == '-'))
        return 1;
    return 0;
}

// Solo dígitos en s[start, end), y al menos uno
static bool onlyDigits(std::string const & s, size_t start, size_t end)
{
    if (start >= end)
        return false;
    for (size_t i = start; i < end; i++)
    {
        if (!std::isdigit(static_cast<unsigned char>(s[i])))
            return false;
    }
    return true;
}

// Dígitos con exactamente un punto en s[start, end), y al menos un dígito
static bool decimalShape(std::string const & s, size_t start, size_t end)
{
    int digits = 0;
    int dots = 0;

    for (size_t i = start; i < end; i++)
    {
        if (std::isdigit(static_cast<unsigned char>(s[i])))
            digits++;
        else if (s[i] == '.')
            dots++;
        else
            return false;
    }
    return digits > 0 && dots == 1;
}

static bool isInt(std::string const & s)
{
    return onlyDigits(s, skipSign(s), s.length());
}

static bool isDouble(std::string const & s)
{
    return decimalShape(s, skipSign(s), s.length());
}

static bool isFloat(std::string const & s)
{
    if (s.empty() || s[s.length() - 1] != 'f')
        return false;
    return decimalShape(s, skipSign(s), s.length() - 1);
}

enum Type { CHAR, INT, FLOAT, DOUBLE, PSEUDO, INVALID };

static Type detectType(std::string const & s)
{
    if (s.empty())
        return INVALID;
    if (isPseudoLiteral(s))
        return PSEUDO;
    if (isChar(s))
        return CHAR;
    if (isInt(s))
        return INT;
    if (isFloat(s))
        return FLOAT;
    if (isDouble(s))
        return DOUBLE;
    return INVALID;
}

template <typename T>
static std::string fmt(T v)
{
    std::ostringstream oss; //escribe en un string en memoria en vez de en pantalla
    oss << v; // escribe el numero como texto
    std::string s = oss.str();
    if (s.find('.') == std::string::npos && s.find('e') == std::string::npos)
        s += ".0";
    return s;
}

// Comprobaciones de char e int (reciben double: cualquier origen cabe sin pérdida)
static void printChar(double d)
{
    std::cout << "char: ";
    if (d != d || d < 0 || d > 127)
        std::cout << "impossible";
    else if (!std::isprint(static_cast<int>(d)))
        std::cout << "Non displayable";
    else
        std::cout << "'" << static_cast<char>(d) << "'";
    std::cout << std::endl;
}

static void printInt(double d)
{
    std::cout << "int: ";
    if (d != d
        || d < static_cast<double>(std::numeric_limits<int>::min())
        || d > static_cast<double>(std::numeric_limits<int>::max()))
        std::cout << "impossible";
    else
        std::cout << static_cast<int>(d);
    std::cout << std::endl;
}

// Una función por tipo de origen
static void fromChar(char c)
{
    printChar(static_cast<double>(c));
    std::cout << "int: " << static_cast<int>(c) << std::endl;
    std::cout << "float: " << fmt(static_cast<float>(c)) << "f" << std::endl;
    std::cout << "double: " << fmt(static_cast<double>(c)) << std::endl;
}

static void fromInt(long v)
{
    printChar(static_cast<double>(v));
    printInt(static_cast<double>(v));
    std::cout << "float: " << fmt(static_cast<float>(v)) << "f" << std::endl;
    std::cout << "double: " << fmt(static_cast<double>(v)) << std::endl;
}

static void fromFloat(float f)
{
    printChar(static_cast<double>(f));
    printInt(static_cast<double>(f));
    std::cout << "float: " << fmt(f) << "f" << std::endl;
    std::cout << "double: " << fmt(static_cast<double>(f)) << std::endl;
}

static void fromDouble(double d)
{
    double fmax = static_cast<double>(std::numeric_limits<float>::max());

    printChar(d);
    printInt(d);
    std::cout << "float: ";
    if (d < -fmax || d > fmax)
        std::cout << "impossible";
    else
        std::cout << fmt(static_cast<float>(d)) << "f";
    std::cout << std::endl;
    std::cout << "double: " << fmt(d) << std::endl;
}

static void fromPseudo(std::string const & s)
{
    // "-inf" y "+inf" acaban en 'f' pero son double, por eso se comparan enteros
    bool isF = (s == "nanf" || s == "+inff" || s == "-inff");
    std::string base = isF ? s.substr(0, s.length() - 1) : s;

    std::cout << "char: impossible" << std::endl;
    std::cout << "int: impossible" << std::endl;
    std::cout << "float: " << base << "f" << std::endl;
    std::cout << "double: " << base << std::endl;
}

static void fromInvalid()
{
    std::cout << "char: impossible" << std::endl;
    std::cout << "int: impossible" << std::endl;
    std::cout << "float: impossible" << std::endl;
    std::cout << "double: impossible" << std::endl;
}

void ScalarConverter::convert(std::string const & literal)
{
    switch (detectType(literal))
    {
        case CHAR:
            fromChar(literal[0]);
            break;
        case INT:
            fromInt(std::strtol(literal.c_str(), NULL, 10));
            break;
        case FLOAT:
            fromFloat(static_cast<float>(std::strtod(literal.c_str(), NULL)));
            break;
        case DOUBLE:
            fromDouble(std::strtod(literal.c_str(), NULL));
            break;
        case PSEUDO:
            fromPseudo(literal);
            break;
        default:
            fromInvalid();
    }
}