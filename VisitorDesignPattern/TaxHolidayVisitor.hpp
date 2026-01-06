#pragma once

#include "Visitor.hpp"

class TaxHolidayVisitor : public Visitor
{
public:
    double visit(const Liquor* liquorItem) const override;
    double visit(const Tobacco* tobaccoItem) const override;
    double visit(const Necessity* necessityItem) const override;
};
