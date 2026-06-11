#include <iostream>

class Fraction
{
private:
	int numerator_;
	int denominator_;

    void reduce() {
        int a = numerator_;
        int b = denominator_;
    
        if (a < 0) a = -a;
        if (b < 0) b = -b;
    
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
    
        numerator_ /= a;
        denominator_ /= a;
    
        if (denominator_ < 0) {
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }
}
        
public:
    int get_n() { return numerator_; }
    int get_d() { return denominator_; }


	Fraction(int numerator, int denominator)
	{
		numerator_ = numerator;
		denominator_ = denominator;
        reduce();
	}
    
    bool operator> (Fraction f2){return numerator_ * f2.denominator_ > f2.numerator_ * denominator_ ;}
    bool operator< (Fraction f2){return f2 > *this;}
    bool operator== (Fraction f2){return numerator_ * f2.denominator_ == f2.numerator_ * denominator_ ;}
    bool operator!= (Fraction f2){return !(*this == f2);}
    bool operator <= (Fraction f2){return !(*this > f2);}
    bool operator >= (Fraction f2){return !(*this < f2);}

    Fraction operator+ (Fraction f2) {
        Fraction res = *this;
        res.numerator_ = ((numerator_ * f2.denominator_) + (f2.numerator_ * denominator_));
        res.denominator_ = denominator_ * f2.denominator_;
        res.reduce();  
        return res;
        }

    Fraction operator- (Fraction f2) {
        Fraction res = *this;
        res.numerator_ = ((numerator_ * f2.denominator_) - (f2.numerator_ * denominator_));
        res.denominator_ = denominator_ * f2.denominator_;
        res.reduce();
        return res;
    }

Fraction operator* (Fraction f2) {
    Fraction res = *this;
    res.numerator_ = (numerator_ * f2.numerator_);
    res.denominator_ = (denominator_ * f2.denominator_);
    res.reduce();
    return res;
}
    Fraction operator/ (Fraction f2){
        Fraction res = *this;
        res.numerator_ = (numerator_ * f2.denominator_);
        res.denominator_ = (denominator_ * f2.numerator_);
        res.reduce();
        return res;
    }

	Fraction& operator ++ () {
		numerator_ += denominator_;
		return *this;
	}
	Fraction operator ++ (int) {
		Fraction res = *this;
		++(*this);
        res.reduce();
		return res;
	}
	Fraction& operator -- () {
		numerator_ -= denominator_;
        reduce();
		return *this;
	}
	Fraction operator -- (int) {
		Fraction res = *this;
		--(*this);
        res.reduce();
		return res;
	}

    Fraction operator-() const {return Fraction(-numerator_, denominator_);}
        
};

int main()
{
    int user_num1, user_den1, user_num2, user_den2;
    
    std::cout << "Введите числитель дроби 1: ";
    std::cin >> user_num1;
    std::cout << "Введите знаменатель дроби 1: ";
    std::cin >> user_den1;
    
    std::cout << "Введите числитель дроби 2: ";
    std::cin >> user_num2;
    std::cout << "Введите знаменатель дроби 2: ";
    std::cin >> user_den2;
    
    Fraction f1(user_num1, user_den1);
    Fraction f2(user_num2, user_den2);
    
    // Базовые арифметические операции
    Fraction sum = f1 + f2;
    Fraction sub = f1 - f2;
    Fraction mult = f1 * f2;
    Fraction div = f1 / f2;
    
    std::cout << f1.get_n() << "/" << f1.get_d() << " + " << f2.get_n() << "/" << f2.get_d() << " = " << sum.get_n() << "/" << sum.get_d() << std::endl;
    std::cout << f1.get_n() << "/" << f1.get_d() << " - " << f2.get_n() << "/" << f2.get_d() << " = " << sub.get_n() << "/" << sub.get_d() << std::endl;
    std::cout << f1.get_n() << "/" << f1.get_d() << " * " << f2.get_n() << "/" << f2.get_d() << " = " << mult.get_n() << "/" << mult.get_d() << std::endl;
    std::cout << f1.get_n() << "/" << f1.get_d() << " / " << f2.get_n() << "/" << f2.get_d() << " = " << div.get_n() << "/" << div.get_d() << std::endl;
    
    
    std::cout << "++" << f1.get_n() << "/" << f1.get_d() << " * " << f2.get_n() << "/" << f2.get_d() << " = ";
    Fraction mult2 = ++f1 * f2;
    std::cout << mult2.get_n() << "/" << mult2.get_d() << std::endl;
    std::cout << "Значение дроби 1 = " << f1.get_n() << "/" << f1.get_d() << std::endl;
    
   
    std::cout << f1.get_n() << "/" << f1.get_d() << "--" << " * " << f2.get_n() << "/" << f2.get_d() << " = ";
    Fraction mult3 = f1-- * f2;
    std::cout << mult3.get_n() << "/" << mult3.get_d() << std::endl;
    std::cout << "Значение дроби 1 = " << f1.get_n() << "/" << f1.get_d() << std::endl;
    
    return 0;
}