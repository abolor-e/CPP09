#include "RPN.hpp"

RPN::RPN() : result(0)
{
    
}

RPN::~RPN()
{

}

RPN::RPN(RPN const& o) : stack_(o.stack_), result(o.result)
{

}

RPN& RPN::operator=(RPN const& o)
{
    if (this != &o)
    {
        result = o.result;
        stack_ = o.stack_;
    }
    return *this;
}

int RPN::inputParse(std::vector<str> &p)
{
    bool stack = false; 
    size_t i = 0;
    long num;
    int Ncount = 0;
    int Ocount = 0;
    int index = 0;
 
    while (i < p.size())
    {
        std::stringstream s(p[i]);
        if (s >> num)
        {
            if (num < 0 || num > 9)
            {
                std::cerr << "Error: Invalid number" << std::endl;
                return (1);
            }
            this->stack_.push_back(num);
            Ncount++;
        }
        else if (p[i].length() == 1)
        {
            if (p[i][0] != '*' && p[i][0] != '+' && p[i][0] != '-' && p[i][0] != '/')
            {
                std::cerr << "Error: Cannot recognize the operation (possible operations includes +,/,-,*)" << std::endl;
                return (1);
            }
            if (p[i][0] == '*')
                this->stack_.push_back(-1);
            else if (p[i][0] == '/')
                this->stack_.push_back(-2);
            else if (p[i][0] == '+')
                this->stack_.push_back(-3);
            else if (p[i][0] == '-')
                this->stack_.push_back(-4);
            Ocount++;
        }
        else
        {
            std::cerr << "Error" << std::endl;
            return (1);
        }
        if (stack == false && Ncount < Ocount)
        {
            std::cerr << "Error: Bad input" << std::endl;
            return (1);
        }
        else if (Ncount == 2 && Ocount == 1 && stack == false)
        {
            stack = true;
            index = Ncount + Ocount - 1;
            if (this->stack_[index] == -1)
                this->result = (this->stack_[index - 2] * this->stack_[index - 1]);
            else if (this->stack_[index] == -2)
                this->result = (this->stack_[index - 2] / this->stack_[index - 1]);
            else if (this->stack_[index] == -3)
                this->result = (this->stack_[index - 2] + this->stack_[index - 1]);
            else if (this->stack_[index] == -4)
                this->result = (this->stack_[index - 2] - this->stack_[index - 1]);
            Ncount = 0;
            Ocount = 0;
            i++;
            continue;
        }
        else if (stack == false && Ncount > 2 && Ncount == Ocount + 1)
        {
            stack = true;
            index = Ncount + Ocount - 1;
            int a = 0;
            while (Ocount > 0)
            {
                if (this->stack_[index - Ocount + 1] == -1)
                    this->result = (this->stack_[index - Ocount - a - 1] * this->stack_[index - Ocount - a]);
                else if (this->stack_[index - Ocount + 1] == -2)
                    this->result = (this->stack_[index - Ocount - a - 1] / this->stack_[index - Ocount - a]);
                else if (this->stack_[index - Ocount + 1] == -3)
                    this->result = (this->stack_[index - Ocount - a - 1] + this->stack_[index - Ocount - a]);
                else if (this->stack_[index - Ocount + 1] == -4)
                    this->result = (this->stack_[index - Ocount - a - 1] - this->stack_[index - Ocount - a]);
                if (result > INT_MAX || result < INT_MIN)
                {
                    std::cerr << "Error: Limits are INT MIN and MAX" << std::endl;
                    return (1);
                }
                this->stack_[index - Ocount - a - 1] = result;
                Ocount--;
                a += 2;
            }

            Ncount = 0;
            Ocount = 0;
            i++;
            continue;
        }
        if (stack == true && Ncount == 1 && Ocount == 1)
        {
            index += Ncount + Ocount;
            int a = 0;
            if (this->stack_[index - Ocount + 1] == -1)
                this->result = result * this->stack_[index - Ocount - a];
            else if (this->stack_[index - Ocount + 1] == -2)
                this->result = result / this->stack_[index - Ocount - a];
            else if (this->stack_[index - Ocount + 1] == -3)
                this->result = result + this->stack_[index - Ocount - a];
            else if (this->stack_[index - Ocount + 1] == -4)
                this->result = result - this->stack_[index - Ocount - a];
            if (result > INT_MAX || result < INT_MIN)
            {
                std::cerr << "Error: Limits are INT MIN and MAX" << std::endl;
                return (1);
            }
            Ncount = 0;
            Ocount = 0;
            i++;
            continue;
        }
        else if (stack == true && Ncount == Ocount)
        {
            index += Ncount + Ocount;
            int a = 0;
            int tmp_result = 0;
            // std::cout << "Iteration: " << i << " Op count: " << Ocount << " Nbr count: " << Ncount << std::endl;
            while (Ocount > 1)
            {
                if (this->stack_[index - Ocount + 1] == -1)
                    tmp_result = (this->stack_[index - Ocount - a - 1] * this->stack_[index - Ocount - a]);
                else if (this->stack_[index - Ocount + 1] == -2)
                    tmp_result = (this->stack_[index - Ocount - a - 1] / this->stack_[index - Ocount - a]);
                else if (this->stack_[index - Ocount + 1] == -3)
                    tmp_result = (this->stack_[index - Ocount - a - 1] + this->stack_[index - Ocount - a]);
                else if (this->stack_[index - Ocount + 1] == -4)
                    tmp_result = (this->stack_[index - Ocount - a - 1] - this->stack_[index - Ocount - a]);
                if (tmp_result > INT_MAX || tmp_result < INT_MIN)
                {
                    std::cerr << "Error: Limits are INT MIN and MAX" << std::endl;
                    return (1);
                }
                this->stack_[index - Ocount - a - 1] = tmp_result;
                Ocount--;
                a += 2;
            }
            if (this->stack_[index - Ocount + 1] == -1)
                this->result = result * this->stack_[index - Ocount - a];
            else if (this->stack_[index - Ocount + 1] == -2)
                this->result = result / this->stack_[index - Ocount - a];
            else if (this->stack_[index - Ocount + 1] == -3)
                this->result = result + this->stack_[index - Ocount - a];
            else if (this->stack_[index - Ocount + 1] == -4)
                this->result = result - this->stack_[index - Ocount - a];
            if (result > INT_MAX || result < INT_MIN)
            {
                std::cerr << "Error: Limits are INT MIN and MAX" << std::endl;
                return (1);
            }
            Ncount = 0;
            Ocount = 0;
            i++;
            continue;
        }
        else if (stack == true && Ncount < Ocount)
        {
            std::cerr << "Error: Bad input" << std::endl;
            return (1);
        }
        i++;
    }
    if (Ncount != 0 || Ocount != 0)
    {
        std::cerr << "Error: Bad input" << std::endl;
        return (1);
    }
    return (0);
}
std::vector<str> RPN::split(str const& s, char delimiter)
{
    std::vector<str> tokens;
    std::istringstream ss(s);
    str piece;

    while (getline(ss, piece, delimiter))
    {
        tokens.push_back(piece);
    }
    return tokens;
}

int RPN::mainFunc(const str& s)
{
    std::vector<str> piece = split(s, ' ');
    if (piece.size() < 3)
    {
        std::cerr << "Error" << std::endl;
        return (1);
    }
    if (inputParse(piece) == 1)
        return (1);
    std::cout << this->result << std::endl;
    return (0);
}