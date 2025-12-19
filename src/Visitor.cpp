#include "Visitor.hpp"
#include "Raider.hpp"
#include "Elf.hpp"
#include "Knight.hpp"
#include <iostream>

void PrintVisitor::visit(Raider& r) {
    std::cout << "Raider: " << r.get_name() << " (" << r.get_x() << "," << r.get_y() << ")\n";
}
void PrintVisitor::visit(Elf& e) {
    std::cout << "   Elf: " << e.get_name() << " (" << e.get_x() << "," << e.get_y() << ")\n";
}
void PrintVisitor::visit(Knight& k) {
    std::cout << "Knight: " << k.get_name() << " (" << k.get_x() << "," << k.get_y() << ")\n";
}