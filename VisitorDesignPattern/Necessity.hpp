#pragma once
#include "Visitable.hpp"

class Necessity : public Visitable
{
public:
    explicit Necessity(double item);
    double getPrice() const;
    double accept(const Visitor* visitor) const override;

private:
    double price;
};
