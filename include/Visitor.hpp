#ifndef VISITOR_HPP
#define VISITOR_HPP

class Raider;
class Elf;
class Knight;

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Raider& r) = 0;
    virtual void visit(Elf& e) = 0;
    virtual void visit(Knight& k) = 0;
};

class PrintVisitor : public Visitor {
public:
    void visit(Raider& r) override;
    void visit(Elf& e) override;
    void visit(Knight& k) override;
};

#endif