#include "ScalarConverter.hpp"
#include <iostream>
#include <sstream>
#include <cctype>
#include <iomanip>

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter&) {}

ScalarConverter::~ScalarConverter() {}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter&)
{
    return (*this);
}

void ScalarConverter::convert(std::string str)
{
    if (str.empty())
        return ;
    std::ostringstream saida;
    if (str.size() == 1 && isprint(str[0]))
    {
        char c = str[0];
        if (isdigit(c))
        {
            std::istringstream entrada(str);
            int d;
            if (!(entrada >> d))
                return ;
            std::cout << "char: " << "Non displayable" << std::endl;
            std::cout << "int: " << d << std::endl;
            saida << std::fixed << std::setprecision(1) << "float: " << static_cast<float>(d) << 'f';
            std::cout << saida.str() << std::endl;
            saida.str("");
            saida << "double: " << static_cast<double>(d);
            std::cout << saida.str() << std::endl;
            saida.str("");
        }
        else
        {
            std::cout << "char: " << "'" << c << "'" << std::endl;
            std::cout << "int: " << static_cast<int>(c) << std::endl;
            saida << std::fixed << std::setprecision(1) << "float: " << static_cast<float>(c) << 'f' << std::endl;
            std::cout << saida.str();
            saida.str("");
            saida << "double: " << static_cast<double>(c);
            std::cout << saida.str() << std::endl;
            saida.str("");
        }
    }
}