#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange()
{

}

BitcoinExchange::~BitcoinExchange()
{

}

BitcoinExchange::BitcoinExchange(BitcoinExchange const &o) : DMap(o.DMap)
{
    *this = o;
}

BitcoinExchange& BitcoinExchange::operator=(BitcoinExchange const &o)
{
    if (this != &o)
    {
        this->DMap = o.DMap;
    }
    return *this;
}

int* BitcoinExchange::dateCheck(int arr[3], str& d)
{
    std::string date[3];
    size_t dash1 = d.find('-');
    if (dash1 == std::string::npos)
    {
        std::cerr << "Error: From date data dash is not found (YYYY\033[31m-\033[0mMM\033[31m-\033[0mDD)!" << std::endl;
        return (0);
    }
    size_t dash2 = d.find('-', dash1 + 1);
    if (dash2 == std::string::npos)
    {
        std::cerr << "Error: From date data dash is not found (YYYY\033[31m-\033[0mMM\033[31m-\033[0mDD)!" << std::endl;
        return (0);
    }
    date[0] = d.substr(0, dash1);
    date[1] = d.substr(dash1 + 1, dash2 - dash1 - 1);
    date[2] = d.substr(dash2 + 1);

    for (int i = 0; i < 3; i++)
    {
        for (size_t a = 0; a < date[i].length(); a++)
        {
            if (!isdigit(static_cast<unsigned char>(date[i][a])))
            {
                std::cout << date[i][a];
                std::cerr << "Error: Non digit characters are found from date attribute!" << std::endl;
                return (0);
            }
        }
    }
    int i = 0;
    while (i < 3)
    {
        arr[i] = std::atoi(date[i].c_str());
        i++;
    }
    if (arr[0] < 2009 || arr[0] > 2022)
    {
        std::cout << "Error: Bad input" << " => " << d << std::endl;
        return (0);
    }
    if (arr[1] < 1 || arr[1] > 12)
    {
        std::cout << "Error: Bad input" << " => " << d << std::endl;
        return (0);
    }
    if (arr[2] < 1 || arr[2] > 31)
    {
        std::cout << "Error: Day issue!" << std::endl;
        return (0);
    }
    if (arr[1] == 4 || arr[1] == 6 || arr[1] == 9 || arr[1] == 11)
    {
        if (arr[2] > 30)
        {
            std::cout << "Error: Day issue (Some months have only 30 days)!" << std::endl;
            return (0);
        }
    }
    if (arr[1] == 2)
    {
        if ((arr[0] != 2020 && arr[0] != 2016 && arr[0] != 2012) && arr[2] > 28)
        {
            std::cout << "Error: Day issue (February has 28 days USUALLY)!" << std::endl;
            return (0);
        }
        if (arr[0] == 2020 || arr[0] == 2016 || arr[0] == 2012)
        {
            if (arr[2] > 29)
            {
                std::cout << "Error: Day issue (LEAP YEAR 30DAYS)!" << std::endl;
                return (0);
            }
        }
    }
    return (arr);
}

float BitcoinExchange::exchange_rateCheck(str& e, int inp)
{
    float retFloat;
    size_t dot = e.find('.');
    
    if (dot != std::string::npos)
    {
        if (e.empty() || e == ".")
        {
            std::cout << "A dot is not a number or string is empty" << std::endl;
            return (-1);
        }

        int conv = static_cast<int>(dot);
        int i = conv - 1;
        while (i >= 0)
        {
            if (i == 0 && !isdigit(e[i]) && e[i] != '+')
            {
                std::cout << "Error: Unrecognized character found!" << std::endl;
                return (-1);
            }
            if (!isdigit(e[i]) && i != 0)
            {
                std::cout << "Error: Exchange rate has to be a number" << std::endl;
                return (-1);
            }
            i--;
        }
        for (size_t i = dot + 1; i < e.length(); i++)
        {
            if (!isdigit(e[i]))
            {
                std::cout << "Error: Exchange rate has to be a number" << std::endl;
                return (-1);
            }
        }
    }
    else if (dot == std::string::npos)
    {
        for (size_t i = 0; i < e.length(); i++)
        {
            if (!isdigit(e[i]) && e[i] == '-' && i == 0)
            {
               std::cerr << "Error: Not a positive number" << std::endl;
                return (-1); 
            }
            else if (!isdigit(e[i]))
            {
                std::cerr << "Error: Exchange rate has to be a number" << std::endl;
                return (-1);
            }
        }
    }
    std::istringstream ss(e);
    ss >> retFloat;
    if (ss.fail())
    {
        std::cerr << "Error: Input string stream failed!" << std::endl;
        return (-1);
    }
    if (inp == 1)
    {
        if (retFloat > 1000)
        {
            std::cerr << "Error: Too large number" << std::endl;
            return (-1);
        }
        else if (retFloat < 0)
        {
            std::cerr << "Error: Not a positive number" << std::endl;
            return (-1);
        }
    }
    return (retFloat);
}

void BitcoinExchange::createDBmap(std::map<int, float>& dataMap, int arr[3], float e)
{
    int key = arr[0] * 10000 + arr[1] * 100 + arr[2];

    dataMap[key] = e;
}

int BitcoinExchange::parseDB()
{
    std::map<std::string, float> dataMap;
    int *i;
    float exch;
    str date;
    str exchange_rate;
    int arr[3] = {0};

    std::ifstream file("data.csv");
    if (!file)
    {
        std::cerr << "Error: Could not open DATA file" << std::endl;
        return (1);
    }
    str line;
    std::getline(file, line);
    if (line != "date,exchange_rate")
    {
        std::cerr << "Attribute name not found (date, exchange_rate)!" << std::endl;
        return (1);
    }
    while (std::getline(file, line))
    {
        size_t pos = line.find(',');
        if (pos != std::string::npos)
        {
            date = line.substr(0, pos);
            if (line.length() < pos + 1)
            {
                std::cerr << "Error: Exchange Rate missing" << std::endl;
                return (1);
            }
            exchange_rate = line.substr(pos + 1);
        }
        else
        {
            std::cerr << "Could not find comma separation!\n\033[31mIn line:\033[0m " << line << std::endl;
            return (1);
        }
        i = dateCheck(arr, date);
        if (i == 0)
            return (1);
        exch = exchange_rateCheck(exchange_rate, 0);
        if (exch == -1)
            return (1); // Could add continue;
        createDBmap(this->DMap, i, exch);
    }
    return (0);
}

int BitcoinExchange::mapKeyFind(int *arr, str date, float exch)
{
    bool i = true;

    int key = arr[0] * 10000 + arr[1] * 100 + arr[2];
    int year = key / 10000;
    int month = (key/100) % 100;
    int day = key % 100;
    std::map<int, float>::iterator it = this->DMap.find(key);
    while (i)
    {
        if (it == this->DMap.end())
        {
            if (day == 1)
            {
                if (year == 2009 && month == 1)
                {
                    std::cout << "Error: Non existent data" << std::endl;
                    return (1);
                }
                if (month != 1)
                {
                    if (month == 4 || month == 6 || month == 9 || month == 11)
                    {
                        month = month - 1;
                        day = 31;
                    }
                    else if (month == 3)
                    {
                        month = month - 1;
                        if (year == 2016 || year == 2012 || year == 2020)
                            day = 29;
                        else
                            day = 28;
                    }
                    else if (month == 5 || month == 7 || month == 10 || month == 12)
                    {
                        month = month - 1;
                        day = 30;
                    }
                }
                if (month == 1 && year != 2009)
                {
                    year = year - 1;
                    month = 12;
                    day = 31;
                }
                key = year * 10000 + month * 100 + day;
                it = this->DMap.find(key);
            }
            else 
            {
                key = key - 1;
                it = this->DMap.find(key);
            }
        }
        else
            break;
    }
    std::cout << date << " => " << exch << " = " << it->second * exch << std::endl;
    return (0);
}

int BitcoinExchange::parseInputFile(std::ifstream& file)
{
    str line;
    str date;
    str exchange_rate;
    int *i;
    float exch;
    int arr[3] = {0};
    getline(file, line);
    if (line != "date | value")
    {
        std::cerr << "Attribute naming issue (date | value)!" << std::endl;
        return (1);
    }
    while (getline(file, line))
    {
        size_t pos = line.find('|');
        if (pos != std::string::npos)
        {
            if (pos == 0)
            {
                std::cout << "Error: Bad data" << std::endl;
                return (1);
            }
            date = line.substr(0, pos - 1);
            i = dateCheck(arr, date);
            if (i == 0)
                continue;
            size_t lineLen = line.length();
            if (lineLen < pos + 2)
            {
                std::cout << "Error: Bad data" << std::endl;
                return (1);
            }
            exchange_rate = line.substr(pos + 2, lineLen);
            exch = exchange_rateCheck(exchange_rate, 1);
            if (exch == -1)
                continue;
        }
        else
        {
            std::cerr << "Could not find '|' separation!\n\033[31mIn line:\033[0m " << line << std::endl;
            return (1);
        }
        if (mapKeyFind(i, date, exch) == 1)
            continue;
    }
    return (0);
}

int BitcoinExchange::headFunc(const str& file)
{
    if (parseDB() == 1)
        return (1);
    std::ifstream infile(file.c_str());
    if (!infile)
    {
        std::cerr << "Error: Could not open INPUT file" << std::endl;
        return (1);
    }
    if (parseInputFile(infile) == 1)
        return (1);
    infile.close();
    return (0);
}
