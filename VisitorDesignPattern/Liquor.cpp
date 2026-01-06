#include "Liquor.hpp"
#include "Visitor.hpp"

Liquor::Liquor(double item) : price(item) {}

double Liquor::getPrice() const
{
    return price;
}

double Liquor::accept(const Visitor* visitor) const
{
    return visitor->visit(this);
}
