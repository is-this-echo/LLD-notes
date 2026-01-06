#include "Necessity.hpp"
#include "Visitor.hpp"

Necessity::Necessity(double item) : price(item) {}

double Necessity::getPrice() const
{
    return price;
}

double Necessity::accept(const Visitor* visitor) const
{
    return visitor->visit(this);
}
