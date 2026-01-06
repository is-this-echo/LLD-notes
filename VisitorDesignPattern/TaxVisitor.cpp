#include "TaxVisitor.hpp"
#include "Liquor.hpp"
#include "Tobacco.hpp"
#include "Necessity.hpp"

#include <iostream>

double TaxVisitor::visit(const Liquor* liquorItem) const
{
    std::cout << "Liquor item: Price with tax ";
    return liquorItem->getPrice() * 1.28;
}

double TaxVisitor::visit(const Tobacco* tobaccoItem) const
{
    std::cout << "Tobacco item: Price with tax ";
    return tobaccoItem->getPrice() * 1.48;
}

double TaxVisitor::visit(const Necessity* necessityItem) const
{
    std::cout << "Necessity item: Price with tax ";
    return necessityItem->getPrice() * 1.18;
}
