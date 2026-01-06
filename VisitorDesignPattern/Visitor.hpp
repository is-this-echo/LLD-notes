#pragma once

class Liquor;
class Tobacco;
class Necessity;

class Visitor
{
public:
    virtual ~Visitor() = default;

    virtual double visit(const Liquor* liquorItem) const = 0;
    virtual double visit(const Tobacco* tobaccoItem) const = 0;
    virtual double visit(const Necessity* necessityItem) const = 0;
};
