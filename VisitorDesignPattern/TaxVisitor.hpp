#pragma once

#include "Visitor.hpp"

class TaxVisitor : public Visitor
{
public:
    double visit(const Liquor* liquorItem) const override;
    double visit(const Tobacco* tobaccoItem) const override;
    double visit(const Necessity* necessityItem) const override;
};
