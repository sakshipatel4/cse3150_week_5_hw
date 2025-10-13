#include "fraction.h"
#include <stdexcept>
#include <iostream>

void Fraction::checkForNullPointers() const {
    if (numer_ == nullptr || denom_ == nullptr) {
        throw std::runtime_error("can't dereference null pointers");
    }
}

// Default constructor
Fraction::Fraction() : numer_(new int(0)), denom_(new int(1)) {
    std::cout << "I am in the default constructor" << std::endl;
}

// Custom constructor
Fraction::Fraction(int numerator, int denominator) : numer_(new int(numerator)), denom_(new int(denominator)) {
    std::cout << "I am in the custom constructor" << std::endl;
    if (denominator == 0) {
        throw std::runtime_error("Can't divide by zero!");
    }
}

// Copy constructor
Fraction::Fraction(const Fraction& other) : numer_(nullptr), denom_(nullptr) {
    std::cout << "I am in the copy constructor" << std::endl;
    if (other.numer_ != nullptr && other.denom_ != nullptr) {
        numer_ = new int(*other.numer_);
        denom_ = new int(*other.denom_);
    }
}

// Move constructor
Fraction::Fraction(Fraction&& other) noexcept : numer_(other.numer_), denom_(other.denom_) {
    std::cout << "I am in the move constructor" << std::endl;
    other.numer_ = nullptr;
    other.denom_ = nullptr;
}

// Destructor
Fraction::~Fraction() {
    std::cout << "I am in the destructor" << std::endl;
    delete numer_;
    delete denom_;
}

// lvalue assignment operator
Fraction& Fraction::operator=(const Fraction& other) {
    std::cout << "I am in the assignment operator (lvalue)" << std::endl;
    if (this != &other) {
        // Delete existing memory
        delete numer_;
        delete denom_;
        
        // Allocate new memory and copy values
        if (other.numer_ != nullptr && other.denom_ != nullptr) {
            numer_ = new int(*other.numer_);
            denom_ = new int(*other.denom_);
        } else {
            numer_ = nullptr;
            denom_ = nullptr;
        }
    }
    return *this;
}

// rvalue assignment operator
Fraction& Fraction::operator=(Fraction&& other) noexcept {
    std::cout << "I am in the assignment operator (rvalue)" << std::endl;
    if (this != &other) {
        // Delete existing memory
        delete numer_;
        delete denom_;
        
        // Steal resources
        numer_ = other.numer_;
        denom_ = other.denom_;
        
        // Set other to null
        other.numer_ = nullptr;
        other.denom_ = nullptr;
    }
    return *this;
}

// Plus operator
Fraction operator+(const Fraction& lhs, const Fraction& rhs) {
    std::cout << "I am in the plus operator" << std::endl;
    lhs.checkForNullPointers();
    rhs.checkForNullPointers();
    
    int new_numer = (*lhs.numer_) * (*rhs.denom_) + (*rhs.numer_) * (*lhs.denom_);
    int new_denom = (*lhs.denom_) * (*rhs.denom_);
    
    return Fraction(new_numer, new_denom);
}

// Multiplication operator
Fraction operator*(const Fraction& lhs, const Fraction& rhs) {
    std::cout << "I am in the multiplication operator" << std::endl;
    lhs.checkForNullPointers();
    rhs.checkForNullPointers();
    
    int new_numer = (*lhs.numer_) * (*rhs.numer_);
    int new_denom = (*lhs.denom_) * (*rhs.denom_);
    
    return Fraction(new_numer, new_denom);
}

// Stream operator
std::ostream& operator<<(std::ostream& os, const Fraction& fraction) {
    std::cout << "I am in the << operator" << std::endl;
    fraction.checkForNullPointers();
    
    os << *fraction.numer_ << "/" << *fraction.denom_;
    return os;
}

// Convert to decimal
double Fraction::convertToDecimal() const {
    std::cout << "I am in the convertToDecimal" << std::endl;
    checkForNullPointers();
    
    return static_cast<double>(*numer_) / static_cast<double>(*denom_);
}
