#pragma once

#include "Visitable.hpp"

class Liquor : public Visitable
{
public:
    explicit Liquor(double item);
    double getPrice() const;
    double accept(const Visitor* visitor) const override;

private:
    double price;
};
