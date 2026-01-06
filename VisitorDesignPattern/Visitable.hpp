#pragma once


class Visitor;

class Visitable
{
public:
    virtual ~Visitable() = default;
    virtual double accept(const Visitor* visitor) const = 0;
};
