#include <iostream>
#include <vector>
#include <memory>
#include <fstream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <string>
#include <map>
#include <stdexcept>

#include "NPC.h"
#include "Factory.h"
#include "Visitor.h"
#include "Observer.h"


void save_npcs(const std::vector<std::unique_ptr<NPC>>& npcs, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Could not open " << filename << " for writing.\n";
        return;
    }
    for (const auto& npc : npcs) {
        if (!npc->is_alive()) continue;
        std::string t;
        switch (npc->get_type()) {
            case NPC::Type::Bandit: t = "Bandit"; break;
            case NPC::Type::Elf:    t = "Elf"; break;
            case NPC::Type::Knight: t = "Knight"; break;
            default: continue;
        }
        file << t << " " << npc->get_name() << " "
             << npc->get_x() << " " << npc->get_y() << "\n";
    }
    std::cout << "Saved " << filename << " (" 
              << std::count_if(npcs.begin(), npcs.end(), 
                  [](const auto& p){ return p && p->is_alive(); }) 
              << " alive)\n";
}

std::vector<std::unique_ptr<NPC>> load_npcs(const std::string& filename) {
    std::vector<std::unique_ptr<NPC>> npcs;
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    std::string line;
    int line_num = 0;
    while (std::getline(file, line)) {
        ++line_num;
        if (line.empty() || line[0] == '#') continue;
        try {
            auto npc = NPCFactory::load_from_string(line);
            npcs.push_back(std::move(npc));
        } catch (const std::exception& e) {
            std::cerr << "Line " << line_num << ": " << e.what() 
                      << " → skipping: \"" << line << "\"\n";
        }
    }
    return npcs;
}

NPC::Type parse_type(const std::string& s) {
    if (s == "Bandit" || s == "bandit" || s == "b") return NPC::Type::Bandit;
    if (s == "Elf"    || s == "elf"    || s == "e") return NPC::Type::Elf;
    if (s == "Knight" || s == "knight" || s == "k") return NPC::Type::Knight;
    throw std::invalid_argument("Invalid type: " + s);
}

std::string type_to_string(NPC::Type t) {
    switch (t) {
        case NPC::Type::Bandit: return "Bandit";
        case NPC::Type::Elf:    return "Elf";
        case NPC::Type::Knight: return "Knight";
        default: return "Unknown";
    }
}

bool is_name_unique(const std::string& name, const std::vector<std::unique_ptr<NPC>>& npcs) {
    return std::none_of(npcs.begin(), npcs.end(),
        [&](const auto& p) { return p && p->get_name() == name; });
}

std::vector<std::unique_ptr<NPC>> interactive_input() {
    std::vector<std::unique_ptr<NPC>> npcs;
    std::cout << "Interactive NPC entry (type 'done' to finish):\n";
    std::cout << "Format: <type> <name> <x> <y>\n";
    std::cout << "Types: Bandit/b, Elf/e, Knight/k (case-insensitive)\n";
    std::cout << "Coords: integers in [0, 500]\n";
    std::cout << "Example: e Leaf 100 200\n";
    std::cout << "──────────────────────────────────────────────\n";

    std::string line;
    int count = 0;
    while (true) {
        std::cout << "[" << ++count << "] ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;
        if (line == "done" || line == "exit") break;

        std::istringstream iss(line);
        std::string type_str, name;
        int x, y;
        if (!(iss >> type_str >> name >> x >> y)) {
            std::cerr << "Invalid format. Expected: <type> <name> <x> <y>\n";
            --count;
            continue;
        }

        try {
            auto type = parse_type(type_str);
            if (!is_name_unique(name, npcs)) {
                std::cerr << "Name '" << name << "' already used!\n";
                --count;
                continue;
            }
            auto npc = NPCFactory::create_npc(type, name, x, y);
            npcs.push_back(std::move(npc));
            std::cout << "Added " << type_to_string(type) << ": " << name << "\n";
        } catch (const std::exception& e) {
            std::cerr << e.what() << "\n";
            --count;
        }
    }

    if (npcs.empty()) {
        std::cout << "No NPCs entered. Exiting.\n";
        exit(0);
    }
    return npcs;
}


void print_usage(const char* prog) {
    std::cout << "Usage:\n"
              << "  " << prog << " --file <filename>\n"
              << "  " << prog << " --console\n"
              << "  " << prog << " --help\n";
}

int main(int argc, char* argv[]) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    if (argc < 2) {
        std::cerr << "Missing argument.\n";
        print_usage(argv[0]);
        return 1;
    }

    std::vector<std::unique_ptr<NPC>> npcs;

    try {
        std::string mode = argv[1];
        if (mode == "--help" || mode == "-h") {
            print_usage(argv[0]);
            return 0;
        }
        else if (mode == "--file") {
            if (argc < 3) {
                std::cerr << "Filename required after --file\n";
                return 1;
            }
            std::string filename = argv[2];
            std::cout << "Loading NPCs from '" << filename << "'...\n";
            npcs = load_npcs(filename);
            if (npcs.empty()) {
                std::cerr << "No valid NPCs loaded from " << filename << "\n";
                return 1;
            }
        }
        else if (mode == "--console") {
            npcs = interactive_input();
        }
        else {
            std::cerr << "Unknown mode: " << mode << "\n";
            print_usage(argv[0]);
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }

    std::cout << "Initial NPC list (" << npcs.size() << " total):\n";
    PrintVisitor printer;
    for (auto& npc : npcs) {
        npc->accept(printer);
    }

    save_npcs(npcs, "initial.txt");
    ConsoleObserver console;
    FileObserver logger;

    std::cout << "Battle Mode (distance ≤ 100)\n";
    BattleVisitor battler(&console, &logger);
    npcs.erase(
        std::remove_if(npcs.begin(), npcs.end(),
            [](const auto& p) { return !p || !p->is_alive(); }),
        npcs.end()
    );

    const int R = 100;
    int battles = 0;
    for (size_t i = 0; i < npcs.size(); ++i) {
        for (size_t j = i + 1; j < npcs.size(); ++j) {
            int dx = npcs[i]->get_x() - npcs[j]->get_x();
            int dy = npcs[i]->get_y() - npcs[j]->get_y();
            if (dx*dx + dy*dy <= R*R) {
                battler.visit_battle(*npcs[i], *npcs[j]);
                ++battles;
            }
        }
    }

    std::cout << battles << " battle(s) simulated.\n";
    std::cout << "Final survivors:\n";
    int alive = 0;
    for (auto& npc : npcs) {
        if (npc->is_alive()) {
            npc->accept(printer);
            ++alive;
        }
    }
    std::cout << "→ Total alive: " << alive << " / " << npcs.size() << "\n";

    save_npcs(npcs, "final.txt");

    return 0;
}