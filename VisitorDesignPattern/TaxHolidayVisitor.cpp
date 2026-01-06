#include "TaxHolidayVisitor.hpp"
#include "Liquor.hpp"
#include "Tobacco.hpp"
#include "Necessity.hpp"

#include <iostream>

double TaxHolidayVisitor::visit(const Liquor* liquorItem) const
{
    std::cout << "Liquor item: Price with tax ";
    return liquorItem->getPrice() * 1.18;
}

double TaxHolidayVisitor::visit(const Tobacco* tobaccoItem) const
{
    std::cout << "Tobacco item: Price with tax ";
    return tobaccoItem->getPrice() * 1.28;
}

double TaxHolidayVisitor::visit(const Necessity* necessityItem) const
{
    std::cout << "Necessity item: Price with tax ";
    return necessityItem->getPrice();
}
