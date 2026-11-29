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

void ScalarConverter::convert(std::string str)
{
	if (str.empty())
		return ;
	std::ostringstream saida;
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
		return ;
	}
    if (str == "-inf" || str == "-inff")
    {
        std::cout << "char: impossible\n";
        std::cout << "int: impossible\n";
        std::cout << "float: -inff\n";
        std::cout << "double: -inf" << std::endl;
        return ;
    }
    if (str == "+inf" || str == "+inff")
    {
        std::cout << "char: impossible\n";
        std::cout << "int: impossible\n";
        std::cout << "float: +inff\n";
        std::cout << "double: +inf" << std::endl;
        return ;
    }
    if (str == "nan" || str == "nanf")
    {
        std::cout << "char: impossible\n";
        std::cout << "int: impossible\n";
        std::cout << "float: nanf\n";
        std::cout << "double: nan" << std::endl;
        return ;
    }
	std::istringstream entrada(str);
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
        return ;
	}
    entrada.clear();
    entrada.seekg(0);
    float f;
    if (entrada >> f)
    {
        char r;
        if (entrada >> r)
        {
            entrada.peek();
            if (r == 'f' && entrada.eof())
            {
                entrada.seekg(0);
                int t;
                float fractional;
                entrada >> t;
                if (t < 0 || t > 127)
		            std::cout << "char: " << "impossible" << std::endl;
                else if ((t >= 0 && t <= 31) || t == 127)
                    std::cout << "char: " << "Non displayable" << std::endl;
                else
                    std::cout << "char: " << "'" << static_cast<char>(f) << "'" << std::endl;
                if ((f <= INT_MIN - 1.0) || (f >= INT_MAX + 1.0))
                    std::cout << "int: impossible" << std::endl;
                else
                    std::cout << "int: " << static_cast<int>(f) << std::endl;
                if (!std::modf(f, &fractional))
		            saida << std::fixed << std::setprecision(1);
                saida << "float: " << f << 'f';
		        std::cout << saida.str() << std::endl;
		        saida.str("");
		        saida << "double: " << static_cast<double>(f);
		        std::cout << saida.str() << std::endl;
		        saida.str("");
                return ;
            }
        }
    }
    entrada.clear();
    entrada.seekg(0);
    double d;
    if (entrada >> d && entrada.eof())
    {
        entrada.seekg(0);
        int t;
        float fl;
        double fractional;
        entrada >> t;
	    if (t < 0 || t > 127)
		    std::cout << "char: " << "impossible" << std::endl;
        else if ((t >= 0 && t <= 31) || t == 127)
            std::cout << "char: " << "Non displayable" << std::endl;
        else
            std::cout << "char: " << "'" << static_cast<char>(d) << "'" << std::endl;
        if ((d <= INT_MIN - 1.0) || (d >= INT_MAX + 1.0))
                std::cout << "int: impossible" << std::endl;
            else
                std::cout << "int: " << static_cast<int>(d) << std::endl;
        entrada.clear();
        entrada.seekg(0);
        entrada >> fl;
        if (!std::modf(d, &fractional))
            saida << std::fixed << std::setprecision(1);
        if (d < -FLT_MAX || d > FLT_MAX)
            std::cout << "float: impossible";
        else
	        saida << "float: " << static_cast<float>(d) << 'f';
	    std::cout << saida.str() << std::endl;
	    saida.str("");
	    saida << "double: " << d;
	    std::cout << saida.str() << std::endl;
	    saida.str("");
        return ;
    }
    const char *s = str.c_str();
    int it = 0;
    if (s[0] == '-' || s[0] == '+')
            it++;
    int point = 0;
    for (; s[it]; it++)
    {
        if ((!isdigit(s[it]) && s[it] != '.'))
        {
            std::cout << "Invalid Argument." << std::endl;
            return ;
        }
        if (s[it] == '.')
        {
            if (!s[it + 1] || !isdigit(s[it + 1]) || point != 0)
            {
                std::cout << "Invalid Argument." << std::endl;
                return ;
            }
            else
                point++;
        }
    }
    std::cout << "char: impossible\n";
    std::cout << "int: impossible\n";
    std::cout << "float: impossible\n";
    std::cout << "double: impossible" << std::endl;
    return ;
}
