#include "ScalarConverter.hpp"
#include <cctype>
#include <iomanip>
#include <climits>
#include <iostream>
#include <cmath>
#include <cfloat>
#include <sstream>

ScalarConverter::ScalarConverter()
{
}

ScalarConverter::ScalarConverter(const ScalarConverter &)
{
}

ScalarConverter::~ScalarConverter()
{
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &)
{
	return (*this);
}

static void FloatToChar(int t, float f)
{
    if (t < 0 || t > 127)
		std::cout << "char: " << "impossible" << std::endl;
    else if ((t >= 0 && t <= 31) || t == 127)
        std::cout << "char: " << "Non displayable" << std::endl;
    else
        std::cout << "char: " << "'" << static_cast<char>(f) << "'" << std::endl;
}

static void DoubleToChar(int t, double d)
{
    if (t < 0 || t > 127)
		std::cout << "char: " << "impossible" << std::endl;
    else if ((t >= 0 && t <= 31) || t == 127)
        std::cout << "char: " << "Non displayable" << std::endl;
    else
        std::cout << "char: " << "'" << static_cast<char>(d) << "'" << std::endl;
}

static bool Treat1Char(std::string str, std::ostringstream &saida)
{
	if (str.size() == 1 && isprint(str[0]) && !isdigit(str[0]))
	{
		char c = str[0];
		std::cout << "char: " << "'" << c << "'" << std::endl;
		std::cout << "int: " << static_cast<int>(c) << std::endl;
	    saida << std::fixed << std::setprecision(1) << "float: " << static_cast<float>(c) << 'f' << std::endl;
		std::cout << saida.str();
		saida.str("");
		saida << "double: " << static_cast<double>(c);
		std::cout << saida.str() << std::endl;
		saida.str("");
		return (true);
	}
    return (false);
}

static bool TreatEspecial(std::string str)
{
    if (str == "-inf" || str == "-inff")
    {
        std::cout << "char: impossible\n";
        std::cout << "int: impossible\n";
        std::cout << "float: -inff\n";
        std::cout << "double: -inf" << std::endl;
        return (true);
    }
    if (str == "+inf" || str == "+inff")
    {
        std::cout << "char: impossible\n";
        std::cout << "int: impossible\n";
        std::cout << "float: +inff\n";
        std::cout << "double: +inf" << std::endl;
        return (true);
    }
    if (str == "nan" || str == "nanf")
    {
        std::cout << "char: impossible\n";
        std::cout << "int: impossible\n";
        std::cout << "float: nanf\n";
        std::cout << "double: nan" << std::endl;
        return (true);
    }
    return (false);
}

static bool TreatInt(std::istringstream &entrada, std::ostringstream &saida)
{
	int i;
	if (entrada >> i && entrada.eof())
	{
        if (i < 0 || i > 127)
		    std::cout << "char: " << "impossible" << std::endl;
        else if ((i >= 0 && i <= 31) || i == 127)
            std::cout << "char: " << "Non displayable" << std::endl;
        else
            std::cout << "char: " << "'" << static_cast<char>(i) << "'" << std::endl;
		std::cout << "int: " << i << std::endl;
		saida << std::fixed << std::setprecision(1) << "float: " << static_cast<float>(i) << 'f';
		std::cout << saida.str() << std::endl;
		saida.str("");
		saida << "double: " << static_cast<double>(i);
		std::cout << saida.str() << std::endl;
		saida.str("");
        return (true);
	}
    entrada.clear();
    entrada.seekg(0);
    return (false);
}

static int countDecimal(std::string str)
{
    int is = 0;
    for (std::string::size_type i = 0; i < str.size(); i++)
    {
        if (str[i] == '.')
            is = i + 1;
    }
    std::string sub;
    if (str[str.size() - 1] == 'f')
        sub = str.substr(is, (str.size() - is - 1));
    else
        sub = str.substr(is, (str.size() - is));
    return (is && !sub.empty() ? sub.size() : 1);
}

static bool TreatFloat(std::istringstream &entrada, std::ostringstream &saida)
{
    float f;
    if (entrada >> f)
    {
        char r;
        if (entrada >> r)
        {
            entrada.peek();
            if (r == 'f' && entrada.eof())
            {
                int t;
                bool toInt = false;
                if ((f > INT_MIN - 1.0) && (f < INT_MAX + 1.0))
                {
                    t = static_cast<int>(f);
                    toInt = true;
                }
                if (!toInt)
                {
                    std::cout << "char: impossible" << std::endl;
                    std::cout << "int: impossible" << std::endl;
                }
                else
                {
                    FloatToChar(t, f);
                    std::cout << "int: " << t << std::endl;
                }
		        saida << std::fixed << std::setprecision(countDecimal(entrada.str()));
                saida << "float: " << f << 'f';
		        std::cout << saida.str() << std::endl;
		        saida.str("");
		        saida << "double: " << static_cast<double>(f);
		        std::cout << saida.str() << std::endl;
		        saida.str("");
                return (true);
            }
        }
    }
    entrada.clear();
    entrada.seekg(0);
    return (false);
}

static bool TreatDouble(std::istringstream &entrada, std::ostringstream &saida)
{
    double d;
    if (entrada >> d && entrada.eof())
    {
        int t;
        bool toInt = false;
	    if ((d > INT_MIN - 1.0) && (d < INT_MAX + 1.0))
        {
            t = static_cast<int>(d);
            toInt = true;
        }
        if (!toInt)
        {
            std::cout << "char: impossible" << std::endl;
            std::cout << "int: impossible" << std::endl;
        }
        else
        {
            DoubleToChar(t, d);
            std::cout << "int: " << t << std::endl;
        }
        saida << std::fixed << std::setprecision(countDecimal(entrada.str()));
        if (d < -FLT_MAX || d > FLT_MAX)
            std::cout << "float: impossible";
        else
	        saida << "float: " << static_cast<float>(d) << 'f';
	    std::cout << saida.str() << std::endl;
	    saida.str("");
	    saida << "double: " << d;
	    std::cout << saida.str() << std::endl;
	    saida.str("");
        return (true);
    }
    return (false);
}

static bool parsingConversor(std::string str)
{
    int point = 0;
    int c = 0;
    std::string::size_type i = 0;
    if (str[i] == '-' || str[i] == '+')
        i++;
    for (; i < str.size(); i++)
    {
        if (str[i] != '.' && str[i] != 'f' && !isdigit(str[i]))
        {
            std::cout << "Invalid Argument." << std::endl;
            return (false);
        }
        if (str[i] == '.')
            point++;
        else if (str[i] == 'f')
            c++;
    }
    if (point > 1 || c > 1)
    {
        std::cout << "Invalid Argument." << std::endl;
        return (false);
    }
    return (true);
}

void ScalarConverter::convert(std::string str)
{
	if (str.empty())
		return ;
	std::ostringstream saida;
    std::istringstream entrada(str);
    if (Treat1Char(str, saida) || TreatEspecial(str))
        return ;
    if (!parsingConversor(str))
        return ;
    if (TreatInt(entrada, saida))
        return ;
    else if (TreatFloat(entrada, saida) || TreatDouble(entrada, saida))
        return ;
    std::cout << "char: impossible\n";
    std::cout << "int: impossible\n";
    std::cout << "float: impossible\n";
    std::cout << "double: impossible" << std::endl;
    return ;
}
