// l-system-explorer: A terminal-based L-System fractal renderer
// Generates and displays fractal plants, trees, and curves using
// Lindenmayer systems with turtle graphics and ANSI colors.
// Compile: g++ -std=c++11 -O2 -o lsystem lsystem.cpp

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <sstream>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

// --- ANSI color helpers ---
const std::string RESET   = "\033[0m";
const std::string BOLD    = "\033[1m";
const std::string GREEN   = "\033[32m";
const std::string CYAN    = "\033[36m";
const std::string YELLOW  = "\033[33m";
const std::string RED     = "\033[31m";
const std::string MAGENTA = "\033[35m";
const std::string BLUE    = "\033[34m";
const std::string WHITE   = "\033[37m";

// --- L-System definition ---
struct LSystem {
    std::string name;
    std::string axiom;
    std::map<char, std::string> rules;
    double angle;  // degrees
    std::string color;
    double startAngle; // starting heading in degrees (0=right, 90=up)
};

// --- Point structure ---
struct Point {
    double x, y;
    Point(double x_, double y_) : x(x_), y(y_) {}
};

// --- Segment (line between two points) ---
struct Segment {
    Point p1, p2;
    Segment(const Point& a, const Point& b) : p1(a), p2(b) {}
};

// --- Generate L-System string ---
std::string generate(const LSystem& sys, int iterations) {
    std::string current = sys.axiom;
    for (int i = 0; i < iterations; ++i) {
        std::string next;
        for (char c : current) {
            auto it = sys.rules.find(c);
            if (it != sys.rules.end())
                next += it->second;
            else
                next += c;
        }
        current = next;
    }
    return current;
}

// --- Simulate turtle and collect segments ---
std::vector<Segment> simulate(const std::string& cmd, const LSystem& sys,
                              double stepLen) {
    std::vector<Segment> segments;
    double x = 0.0, y = 0.0;
    double angle = sys.startAngle;

    // Stack for branching
    std::vector<std::pair<double, double>> posStack;
    std::vector<double> angleStack;

    for (char c : cmd) {
        switch (c) {
            case 'F': {
                double nx = x + std::cos(angle * M_PI / 180.0) * stepLen;
                double ny = y + std::sin(angle * M_PI / 180.0) * stepLen;
                segments.push_back(Segment(Point(x, y), Point(nx, ny)));
                x = nx;
                y = ny;
                break;
            }
            case 'f': {
                double nx = x + std::cos(angle * M_PI / 180.0) * stepLen;
                double ny = y + std::sin(angle * M_PI / 180.0) * stepLen;
                x = nx;
                y = ny;
                break;
            }
            case '+': angle += sys.angle; break;
            case '-': angle -= sys.angle; break;
            case '[':
                posStack.push_back(std::make_pair(x, y));
                angleStack.push_back(angle);
                break;
            case ']':
                if (!posStack.empty()) {
                    x = posStack.back().first;
                    y = posStack.back().second;
                    posStack.pop_back();
                    angle = angleStack.back();
                    angleStack.pop_back();
                }
                break;
            default: break;
        }
    }
    return segments;
}

// --- Render segments to a character grid ---
void render(const std::vector<Segment>& segments, int width, int height,
            const std::string& color, const std::string& title) {
    if (segments.empty()) return;

    // Find bounding box
    double minX = segments[0].p1.x, maxX = segments[0].p1.x;
    double minY = segments[0].p1.y, maxY = segments[0].p1.y;
    for (const auto& seg : segments) {
        for (const auto& p : {seg.p1, seg.p2}) {
            if (p.x < minX) minX = p.x;
            if (p.x > maxX) maxX = p.x;
            if (p.y < minY) minY = p.y;
            if (p.y > maxY) maxY = p.y;
        }
    }

    // Add padding (10% on each side)
    double padX = (maxX - minX) * 0.1;
    double padY = (maxY - minY) * 0.1;
    if (padX < 0.01) padX = 1.0;
    if (padY < 0.01) padY = 1.0;
    minX -= padX; maxX += padX;
    minY -= padY; maxY += padY;

    double rangeX = maxX - minX;
    double rangeY = maxY - minY;

    // Scale to fit, preserving aspect ratio
    double scaleX = (width - 2) / rangeX;
    double scaleY = (height - 4) / rangeY;  // -4 for header+footer
    double scale = std::min(scaleX, scaleY);

    int centerX = width / 2;
    int centerY = (height - 4) / 2 + 2;

    // Create grid
    std::vector<std::vector<bool>> grid(height, std::vector<bool>(width, false));

    // Draw segments
    auto drawLine = [&](double x1, double y1, double x2, double y2) {
        int gx1 = centerX + static_cast<int>(std::round((x1 - (minX + maxX)/2) * scale));
        int gy1 = centerY - static_cast<int>(std::round((y1 - (minY + maxY)/2) * scale));
        int gx2 = centerX + static_cast<int>(std::round((x2 - (minX + maxX)/2) * scale));
        int gy2 = centerY - static_cast<int>(std::round((y2 - (minY + maxY)/2) * scale));

        // Clamp
        gx1 = std::max(0, std::min(width-1, gx1));
        gy1 = std::max(0, std::min(height-1, gy1));
        gx2 = std::max(0, std::min(width-1, gx2));
        gy2 = std::max(0, std::min(height-1, gy2));

        int dx = std::abs(gx2 - gx1);
        int dy = std::abs(gy2 - gy1);
        int steps = std::max(dx, dy);
        if (steps == 0) {
            grid[gy1][gx1] = true;
            return;
        }
        for (int i = 0; i <= steps; ++i) {
            int gx = gx1 + (gx2 - gx1) * i / steps;
            int gy = gy1 + (gy2 - gy1) * i / steps;
            if (gx >= 0 && gx < width && gy >= 0 && gy < height)
                grid[gy][gx] = true;
        }
    };

    for (const auto& seg : segments)
        drawLine(seg.p1.x, seg.p1.y, seg.p2.x, seg.p2.y);

    // Print title
    std::cout << BOLD << WHITE << "  " << title << RESET << "\n";
    std::cout << "  " << std::string(std::max(0, width - 4), '-') << "\n";

    // Print grid
    for (int y = 0; y < height; ++y) {
        std::cout << "  ";
        for (int x = 0; x < width; ++x) {
            if (grid[y][x])
                std::cout << color << "#" << RESET;
            else
                std::cout << " ";
        }
        std::cout << "\n";
    }
}

// --- List all available L-Systems ---
std::vector<LSystem> getSystems() {
    std::vector<LSystem> systems;
    systems.push_back({
        "Fractal Tree (A005)",
        "F",
        {{'F', "FF+[+F-F-F]-[-F+F+F]"}},
        22.5, GREEN, 90.0
    });
    systems.push_back({
        "Koch Snowflake (A006)",
        "F++F++F",
        {{'F', "F-F++F-F"}},
        60.0, CYAN, 0.0
    });
    systems.push_back({
        "Sierpinski Triangle (A007)",
        "F-G-G",
        {{'F', "F-G+F+G-F"}, {'G', "GG"}},
        120.0, YELLOW, 0.0
    });
    systems.push_back({
        "Dragon Curve (A008)",
        "FX",
        {{'X', "X+YF+"}, {'Y', "-FX-Y"}},
        90.0, MAGENTA, 0.0
    });
    systems.push_back({
        "Levy C Curve (A009)",
        "F",
        {{'F', "+F--F+"}},
        45.0, RED, 0.0
    });
    systems.push_back({
        "Hilbert Curve (A010)",
        "X",
        {{'X', "-YF+XFX+FY-"}, {'Y', "+XF-YFY-FX+"}},
        90.0, BLUE, 0.0
    });
    systems.push_back({
        "Pythagoras Tree (A011)",
        "F",
        {{'F', "F[+F]F[-F]F"}},
        25.0, GREEN, 90.0
    });
    return systems;
}

// --- Auto-demo mode: cycle through all systems ---
void demoMode(int width, int height) {
    auto systems = getSystems();

    std::cout << BOLD << "\n  ==========================================\n";
    std::cout << "     L-SYSTEM FRACTAL EXPLORER\n";
    std::cout << "  ==========================================\n";
    std::cout << "  Rendering " << systems.size() << " L-systems in terminal...\n";
    std::cout << "  Press Ctrl+C to skip ahead.\n\n" << RESET;

#ifdef _WIN32
    Sleep(2000);
#else
    usleep(2000000);
#endif

    for (const auto& sys : systems) {
        // Determine the best iteration count for each system
        int maxIter;
        if (sys.name.find("Fractal Tree") != std::string::npos) maxIter = 5;
        else if (sys.name.find("Koch") != std::string::npos) maxIter = 4;
        else if (sys.name.find("Sierpinski") != std::string::npos) maxIter = 5;
        else if (sys.name.find("Dragon") != std::string::npos) maxIter = 8;
        else if (sys.name.find("Levy") != std::string::npos) maxIter = 8;
        else if (sys.name.find("Hilbert") != std::string::npos) maxIter = 4;
        else if (sys.name.find("Pythagoras") != std::string::npos) maxIter = 6;
        else maxIter = 5;

        // Step size decreases with iterations to keep the fractal bounded
        double step = 8.0 / std::pow(1.3, maxIter);
        if (sys.name.find("Koch") != std::string::npos) step = 5.0 / std::pow(1.25, maxIter);
        if (sys.name.find("Sierpinski") != std::string::npos) step = 7.0 / std::pow(1.2, maxIter);
        if (sys.name.find("Hilbert") != std::string::npos) step = 10.0 / std::pow(1.3, maxIter);

        // Show iterations building up
        for (int it = 1; it <= maxIter; ++it) {
            // Clear screen (ANSI)
            std::cout << "\033[2J\033[H";

            std::stringstream title;
            title << sys.name << "  |  Iteration " << it << "/" << maxIter;

            std::string cmd = generate(sys, it);
            auto segs = simulate(cmd, sys, step / std::pow(1.5, maxIter - it));
            render(segs, width, height, sys.color, title.str());

            std::cout << "  " << BOLD << sys.color << "Generated: " << cmd.size()
                      << " characters, " << segs.size() << " segments" << RESET << "\n";

#ifdef _WIN32
            Sleep(400);
#else
            usleep(400000);
#endif
        }

        // Pause on final render
#ifdef _WIN32
        Sleep(1500);
#else
        usleep(1500000);
#endif
    }

    // Final summary
    std::cout << "\033[2J\033[H";
    std::cout << BOLD << "\n  ==========================================\n";
    std::cout << "     L-SYSTEM EXPLORATION COMPLETE\n";
    std::cout << "  ==========================================\n" << RESET;

    auto systems2 = getSystems();
    for (size_t i = 0; i < systems2.size(); ++i) {
        std::cout << "  " << (i+1) << ". " << systems2[i].color
                  << systems2[i].name << RESET << "\n";
    }
    std::cout << "\n  Run with: ./lsystem --demo\n";
    std::cout << "  Interactive: ./lsystem --list\n\n";
}

// --- Interactive mode: list and let user choose ---
void listMode() {
    auto systems = getSystems();
    std::cout << BOLD << "\n  Available L-Systems:\n" << RESET;
    std::cout << "  ----------------------\n";
    for (size_t i = 0; i < systems.size(); ++i) {
        std::cout << "  " << (i+1) << ". " << systems[i].color
                  << systems[i].name << RESET
                  << " (angle=" << systems[i].angle << "°)\n";
        std::cout << "     Axiom: \"" << systems[i].axiom << "\"\n";
        std::cout << "     Rules: ";
        for (const auto& r : systems[i].rules)
            std::cout << r.first << "→" << r.second << "  ";
        std::cout << "\n\n";
    }
}

// --- Single system render ---
void renderSystem(int index, int width, int height) {
    auto systems = getSystems();
    if (index < 0 || index >= (int)systems.size()) {
        std::cerr << "Invalid system index. Use --list to see options.\n";
        return;
    }

    const auto& sys = systems[index];
    int maxIter;
    if (sys.name.find("Fractal Tree") != std::string::npos) maxIter = 5;
    else if (sys.name.find("Koch") != std::string::npos) maxIter = 4;
    else if (sys.name.find("Sierpinski") != std::string::npos) maxIter = 5;
    else if (sys.name.find("Dragon") != std::string::npos) maxIter = 8;
    else if (sys.name.find("Levy") != std::string::npos) maxIter = 8;
    else if (sys.name.find("Hilbert") != std::string::npos) maxIter = 4;
    else if (sys.name.find("Pythagoras") != std::string::npos) maxIter = 6;
    else maxIter = 5;

    double step = 8.0 / std::pow(1.3, maxIter);
    if (sys.name.find("Koch") != std::string::npos) step = 5.0 / std::pow(1.25, maxIter);
    if (sys.name.find("Sierpinski") != std::string::npos) step = 7.0 / std::pow(1.2, maxIter);
    if (sys.name.find("Hilbert") != std::string::npos) step = 10.0 / std::pow(1.3, maxIter);

    std::string cmd = generate(sys, maxIter);
    auto segs = simulate(cmd, sys, step);

    std::stringstream title;
    title << sys.name << " (Iteration " << maxIter << ")";
    render(segs, width, height, sys.color, title.str());
    std::cout << "  " << BOLD << sys.color << "Generated: " << cmd.size()
              << " chars, " << segs.size() << " segments" << RESET << "\n";
}

// --- Main ---
int main(int argc, char* argv[]) {
    int width = 80;
    int height = 24;

    // Parse args
    if (argc > 1) {
        std::string arg = argv[1];
        if (arg == "--demo" || arg == "-d") {
            demoMode(width, height);
            return 0;
        } else if (arg == "--list" || arg == "-l") {
            listMode();
            return 0;
        } else if (arg == "--help" || arg == "-h") {
            std::cout << "Usage: lsystem [OPTION]\n";
            std::cout << "Options:\n";
            std::cout << "  --demo, -d    Auto-demo mode (cycle through all L-systems)\n";
            std::cout << "  --list, -l    List all available L-systems\n";
            std::cout << "  --help, -h    Show this help\n";
            std::cout << "  <number>      Render specific L-system by index\n";
            std::cout << "\nWithout arguments, runs demo mode.\n";
            return 0;
        } else {
            // Try parsing as number
            try {
                int idx = std::stoi(arg);
                renderSystem(idx, width, height);
                return 0;
            } catch (...) {
                std::cerr << "Unknown option: " << arg << "\n";
                return 1;
            }
        }
    }

    // Default: demo mode
    demoMode(width, height);
    return 0;
}