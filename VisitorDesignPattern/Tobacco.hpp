#pragma once

#include "Visitable.hpp"

class Tobacco : public Visitable
{
public:
    explicit Tobacco(double item);
    double getPrice() const;
    double accept(const Visitor* visitor) const override;

private:
    double price;
};
