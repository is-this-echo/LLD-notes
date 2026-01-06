#include "TaxVisitor.hpp"
#include "TaxHolidayVisitor.hpp"

#include "Necessity.hpp"
#include "Liquor.hpp"
#include "Tobacco.hpp"

#include <iostream>
#include <memory>

int main()
{
    auto taxCalc = std::make_unique<TaxVisitor>();
    auto taxHolidayCalc = std::make_unique<TaxHolidayVisitor>();

    auto milk   = std::make_unique<Necessity>(12.5);
    auto vodka  = std::make_unique<Liquor>(82.36);
    auto cigars = std::make_unique<Tobacco>(8.0);

    std::cout << milk->accept(taxCalc.get()) << std::endl;

    return 0;
}
