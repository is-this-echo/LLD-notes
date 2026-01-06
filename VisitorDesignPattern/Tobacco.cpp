#include "Tobacco.hpp"
#include "Visitor.hpp"

Tobacco::Tobacco(double item) : price(item) {}

double Tobacco::getPrice() const
{
    return price;
}

double Tobacco::accept(const Visitor* visitor) const
{
    return visitor->visit(this);
}
