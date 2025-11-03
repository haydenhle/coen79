// Name: Hayden Le
// 1/30/25
// Lab4 - Polynomial

#include <iostream>
#include <cassert>
#include <cmath>
#include "poly.h"
#include <climits>
#include <iomanip>

using namespace std;

namespace coen79_lab4
{
	// polynomial all 0 coeff except for c
	polynomial::polynomial(double c, unsigned int exponent)
	{
		assert(exponent <= MAXIMUM_DEGREE);
		for (int i = 0; i < CAPACITY; i++)
		{
			data [i] = 0;
		}
		data[exponent] = c;
	}

	// set coeff
	void polynomial::assign_coef(double coefficient, unsigned int exponent)
	{
		assert(exponent <= MAXIMUM_DEGREE);
		data[exponent] = coefficient;
	}

	// add to coeff of specified expo
	void polynomial::add_to_coef(double amount, unsigned int exponent) 
	{
        	assert(exponent <= MAXIMUM_DEGREE);
        	data[exponent] += amount;
    	}

	// all coeff in poly set to 0
	void polynomial::clear() 
	{
        	for(int i = 0; i < CAPACITY; i++) 
		{
            		data[i] = 0;
        	}
    	}

	// return antideriv of expo
	polynomial polynomial::antiderivative() const
	{
		assert(degree() < MAXIMUM_DEGREE);
		polynomial a(0, 0);
		a.data[0] = 0;
		
		for (int i = 0; i < MAXIMUM_DEGREE; i++)
		{
			a.data[i+1] = (data[i]/(i+1));
		}
		return a;
	}

	// returns coeff of specified expo
	double polynomial::coefficient(unsigned int exponent) const
	{
		if (exponent > MAXIMUM_DEGREE)
		{
			return 0;
		}
		else
		{
			return data[exponent];
		}
	}

	// return integral from x0 to x1
	double polynomial::definite_integral(double x0, double x1) const 
	{
        	double upper, lower = 0.0;                
		polynomial a;                               
		a = antiderivative();                     
		for(int i = 0; i < MAXIMUM_DEGREE; i++) 
		{  
	    		lower += (a.data[i] * pow(x0,i));      
	    		upper += (a.data[i] * pow(x1,i));      
		}
        	return upper - lower;                       
    	}

	// return highest expo with non-zero coeff
	unsigned int polynomial::degree() const
	{
		for(int i = CAPACITY-1; i >= 0; i--) 
		{  
			if(data[i] != 0)
                	return i;
        	}
        	return 0;
	}

	// returns poly of first deriv of poly
	polynomial polynomial::derivative() const 
	{
        	polynomial a;                                  
		for(int i = 1; i < MAXIMUM_DEGREE; ++i) 
		{      
	    		a.data[i-1] = (data[i] * i);              
		}
        	return a;
    	}

	// returns value of poly of x
	double polynomial::eval(double x) const 
	{
       		double sum = 0.0;
        	for(int i = 0; i < CAPACITY; i++) 
		{
            		sum += (data[i] * pow(x, i));
        	}
        	return sum;
    	}

	// true if poly is all 0
	bool polynomial::is_zero() const 
	{
        	for(int i = 0; i < MAXIMUM_DEGREE; i++) 
		{
            		if(data[i] != 0) 
			{
                		return false;          
	    		}
        	}
        	return true;                           
    	}

	// return next exponent that is larger than e with non-zero coeff
	unsigned int polynomial::next_term(unsigned int e) const 
	{
        	for(int i = e+1; e < MAXIMUM_DEGREE; i++) 
		{       
    			if(data[i] != 0)    
			{			
    				return i;       
			}		
		}
       		return 0;                                   
    	}

	// return next expo that is smaller than e with non-zero coeff
	unsigned int polynomial::previous_term(unsigned int e ) const 
	{
        	for(int i = e-1; i >= 0; i--) 
		{            
	    		if(data[i] != 0)  
			{			
				return i;       
			}			
		}
        	return UINT_MAX;                            
    	}

	// same as eval()
	double polynomial::operator()(double x) const 
	{
        	return eval(x);                           
	}

	// return poly p1 + p2
	polynomial operator+(const polynomial& p1, const polynomial& p2) 
	{
        	polynomial tmp;                                                
		for(int i = 0; i < polynomial::CAPACITY; i++)     
		{		
    			tmp.assign_coef(p1.coefficient(i)+p2.coefficient(i), i);    
		}
       		return tmp;
    	}

	// return poly p1 - p2
	polynomial operator-(const polynomial& p1, const polynomial& p2) 
	{
        	polynomial tmp;
        	for(int i = 0; i < polynomial::CAPACITY; i++)
		{
            		tmp.assign_coef(p1.coefficient(i)-p2.coefficient(i), i);    
		}
        	return tmp;
    	}

	// each term p1 * each term p2
	polynomial operator*(const polynomial& p1, const polynomial& p2) 
	{
        	assert( (p1.degree() + p2.degree()) <= polynomial::MAXIMUM_DEGREE);  
		polynomial tmp;                                                      
		for(int i = 0; i <= p1.degree(); i++)
		{
            		for(int j = 0; j <= p2.degree(); j++)
			{
                		tmp.add_to_coef(p1.coefficient(i)*p2.coefficient(j), i+j); 
			}
		}
		return tmp;
    	}

	// polynomial printed to ostream out
	std::ostream& operator<<(ostream& out, const polynomial& p)
	{
		unsigned int i = p.degree();
		streamsize s = out.precision();
		out << fixed;
		out << setprecision(1);

		// start at most sig
		// move down with previous_term()
		for (int i = p.degree(); i >= 0; i--)
		{
			if (p.degree() == 0)
			{
				out << p.coefficient(0);
			}
			else if (p.coefficient(i) != 0)
			{
				if (i == p.degree())
				{
					// +-ax^i
					out << p.coefficient(i) << "x^" << i << ' ';
				}
				else if (i < p.degree() && i > 1)
				{
					// if neg -, pos +
					if (p.coefficient(1) < 0)
					{
						out << "- ";
					}
					else
					{
						out << "+ ";
					}
					// ax^i
					out << fabs(p.coefficient(i)) << "x^" << i << ' ';
				}
				else if (i == 1)
				{
					// if neg -, pog +
					if (p.coefficient(i) < 0)
					{
						out << "- ";
					}
					else
					{
						out << "+ ";
					}
					// ax
					out << fabs(p.coefficient(i)) << "x ";
				}	
				else if (i == 0)
				{
					// if neg -, pos +
					if (p.coefficient(i) < 0)
					{
						out << "- ";
					}
					else
					{
						out << "+ ";
					}
					// a
					out << fabs(p.coefficient(i));
				}
			}
		}
		out.unsetf(ios_base::floatfield);
		out << setprecision(s);
		return out;
	}
}
