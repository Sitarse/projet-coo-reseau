#include "pg/ui/App.hpp"

#include <cmath>
#include <cstddef>
#include <iomanip>
#include <optional>
#include <sstream>
#include <stdexcept>

namespace pg {

App::App(const Grid& grid)
    : grid(grid) {
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 4;

    window.create(
        sf::VideoMode({1000u, 700u}),
        "PowerGrid Simulator",
        sf::Style::Titlebar | sf::Style::Close,
        sf::State::Windowed,
        settings
    );
    window.setFramerateLimit(60);

    if (!load_font()) {
        throw std::runtime_error("Cannot load a font (put a .ttf file in assets/font.ttf)");
    }

    // Compute node positions inside the left area of the window
    LayoutArea area;
    area.left = 60.0f;
    area.right = 665.0f;
    area.top = 165.0f;
    area.bottom = 575.0f;
    positions = TreeLayout::compute(grid, area);
}

bool App::load_font() {
    // Try bundled font first, then standard Linux and macOS system fonts.
    const char* candidates[] = {
        "assets/font.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };

    for (const char* path : candidates) {
        if (font.openFromFile(path)) {
            return true;
        }
    }
    return false;
}

void App::run() {
    while (window.isOpen()) {
        handle_events();
        draw();
    }
}

void App::handle_events() {
    while (std::optional<sf::Event> event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Escape) {
                window.close();
            } else if (key->code == sf::Keyboard::Key::Space) {
                hud.paused = !hud.paused;
            } else if (key->code == sf::Keyboard::Key::Up) {
                if (hud.steps_per_second < 16.0) {
                    hud.steps_per_second *= 2.0;
                }
            } else if (key->code == sf::Keyboard::Key::Down) {
                if (hud.steps_per_second > 0.5) {
                    hud.steps_per_second /= 2.0;
                }
            } else if (key->code == sf::Keyboard::Key::Num1 || key->code == sf::Keyboard::Key::Numpad1) {
                strategy_index = 0;
                hud.strategy_name = "S1 - Economique";
            } else if (key->code == sf::Keyboard::Key::Num2 || key->code == sf::Keyboard::Key::Numpad2) {
                strategy_index = 1;
                hud.strategy_name = "S2 - Bas carbone";
            } else if (key->code == sf::Keyboard::Key::Num3 || key->code == sf::Keyboard::Key::Numpad3) {
                strategy_index = 2;
                hud.strategy_name = "S3 - Lissage";
            } else if (key->code == sf::Keyboard::Key::S) {
                strategy_index = (strategy_index + 1) % 3;
                if (strategy_index == 0) {
                    hud.strategy_name = "S1 - Economique";
                } else if (strategy_index == 1) {
                    hud.strategy_name = "S2 - Bas carbone";
                } else {
                    hud.strategy_name = "S3 - Lissage";
                }
            } else if (key->code == sf::Keyboard::Key::R) {
                hud.day = 0;
                hud.hour = 0;
                hud.paused = true;
            }
        }
    }
}

void App::draw() {
    window.clear(sf::Color(24, 28, 36));

    draw_legend();
    draw_lines();
    draw_nodes();
    draw_hud();
    draw_side_panel();
    draw_bottom_bar();

    window.display();
}

void App::draw_legend() {
    // Small legend for line load colors above the graph
    struct LegendItem {
        sf::Color color;
        const char* label;
        float x;
    };

    LegendItem items[] = {
        {sf::Color(70, 200, 110), "Ligne < 80%", 18.0f},
        {sf::Color(245, 165, 45), "80% - 100%", 145.0f},
        {sf::Color(235, 65, 65), "Surcharge (>100%)", 260.0f}
    };

    for (const LegendItem& item : items) {
        sf::RectangleShape swatch({14.0f, 6.0f});
        swatch.setPosition({item.x, 105.0f});
        swatch.setFillColor(item.color);
        window.draw(swatch);

        sf::Text label(font, item.label, 12);
        label.setFillColor(sf::Color(180, 192, 210));
        label.setPosition({item.x + 20.0f, 99.0f});
        window.draw(label);
    }
}

void App::draw_lines() {
    const DynamicArray<Line>& lines = grid.get_lines();

    for (std::size_t i = 0; i < lines.get_size(); ++i) {
        const Line& line = lines[i];
        const NodePosition* p1 = TreeLayout::find_position(positions, line.get_start_node());
        const NodePosition* p2 = TreeLayout::find_position(positions, line.get_end_node());
        if (p1 == nullptr || p2 == nullptr) {
            continue;
        }

        float dx = p2->x - p1->x;
        float dy = p2->y - p1->y;
        float length = std::sqrt(dx * dx + dy * dy);
        float angle = std::atan2(dy, dx);

        // Thickness grows with the power flowing through the line
        float flow = static_cast<float>(line.get_flow().get_value());
        float thickness = 2.5f + flow / 8.0f;
        if (thickness > 10.0f) {
            thickness = 10.0f;
        }

        sf::RectangleShape rect({length, thickness});
        rect.setOrigin({0.0f, thickness / 2.0f});
        rect.setPosition({p1->x, p1->y});
        rect.setRotation(sf::radians(angle));
        rect.setFillColor(get_line_color(line.get_load_ratio()));
        window.draw(rect);

        // Show line name near the middle of the segment
        float mid_x = (p1->x + p2->x) / 2.0f;
        float mid_y = (p1->y + p2->y) / 2.0f;
        draw_centered_text(line.get_name(), mid_x, mid_y - 10.0f, 11, sf::Color(175, 185, 200));
    }
}

void App::draw_nodes() {
    for (std::size_t i = 0; i < positions.get_size(); ++i) {
        const Node* node = positions[i].node;
        float x = positions[i].x;
        float y = positions[i].y;

        draw_node_shape(node, x, y);

        // Draw node name centered on the shape
        draw_centered_text(node->get_name(), x, y, 13, sf::Color(18, 22, 30));

        // Draw battery SoC gauge or current power below the node
        if (node->get_role() == NodeRole::Storage) {
            const Storage* storage = dynamic_cast<const Storage*>(node);
            if (storage != nullptr) {
                draw_battery_gauge(storage, x, y + 24.0f);
            }
        } else if (node->get_role() != NodeRole::Junction) {
            std::string power_text = format_number(node->get_power().get_value()) + " MW";
            draw_centered_text(power_text, x, y + 32.0f, 11, sf::Color(190, 202, 220));
        }
    }
}

void App::draw_node_shape(const Node* node, float x, float y) {
    sf::Color outline(230, 236, 245);
    NodeRole role = node->get_role();

    if (role == NodeRole::Junction) {
        // Small circle for junctions
        sf::CircleShape circle(16.0f);
        circle.setOrigin({16.0f, 16.0f});
        circle.setPosition({x, y});
        circle.setFillColor(sf::Color(140, 155, 180));
        circle.setOutlineThickness(2.0f);
        circle.setOutlineColor(outline);
        window.draw(circle);
    } else if (role == NodeRole::Renewable) {
        // Circle for renewable producers (gold for solar, green for wind/other)
        sf::CircleShape circle(22.0f);
        circle.setOrigin({22.0f, 22.0f});
        circle.setPosition({x, y});
        if (node->get_type() == "solar") {
            circle.setFillColor(sf::Color(245, 200, 65));
        } else {
            circle.setFillColor(sf::Color(80, 205, 145));
        }
        circle.setOutlineThickness(2.0f);
        circle.setOutlineColor(outline);
        window.draw(circle);
    } else if (role == NodeRole::Thermal) {
        // Hexagon for thermal plants
        sf::CircleShape hex(23.0f, 6);
        hex.setOrigin({23.0f, 23.0f});
        hex.setPosition({x, y});
        hex.setFillColor(sf::Color(235, 125, 70));
        hex.setOutlineThickness(2.0f);
        hex.setOutlineColor(outline);
        window.draw(hex);
    } else if (role == NodeRole::Consumer) {
        // Square for consumers
        sf::RectangleShape square({38.0f, 38.0f});
        square.setOrigin({19.0f, 19.0f});
        square.setPosition({x, y});
        square.setFillColor(sf::Color(90, 155, 240));
        square.setOutlineThickness(2.0f);
        square.setOutlineColor(outline);
        window.draw(square);
    } else {
        // Wide rectangle for storage (batteries)
        sf::RectangleShape box({46.0f, 32.0f});
        box.setOrigin({23.0f, 16.0f});
        box.setPosition({x, y});
        box.setFillColor(sf::Color(165, 115, 235));
        box.setOutlineThickness(2.0f);
        box.setOutlineColor(outline);
        window.draw(box);
    }
}

void App::draw_battery_gauge(const Storage* storage, float x, float y) {
    double max_e = storage->get_max_energy().get_value();
    double ratio = 0.0;
    if (max_e > 0.0) {
        ratio = storage->get_energy().get_value() / max_e;
    }
    if (ratio < 0.0) {
        ratio = 0.0;
    }
    if (ratio > 1.0) {
        ratio = 1.0;
    }

    float width = 56.0f;
    float height = 10.0f;

    // Background bar
    sf::RectangleShape bg({width, height});
    bg.setOrigin({width / 2.0f, 0.0f});
    bg.setPosition({x, y});
    bg.setFillColor(sf::Color(40, 46, 60));
    bg.setOutlineThickness(1.0f);
    bg.setOutlineColor(sf::Color(180, 190, 210));
    window.draw(bg);

    // Filled part proportional to state of charge
    sf::Color fill_color(80, 210, 120);
    if (ratio < 0.25) {
        fill_color = sf::Color(235, 75, 75);
    } else if (ratio < 0.5) {
        fill_color = sf::Color(245, 175, 55);
    }

    sf::RectangleShape fill({width * static_cast<float>(ratio), height});
    fill.setPosition({x - width / 2.0f, y});
    fill.setFillColor(fill_color);
    window.draw(fill);

    // Percentage label underneath
    int percent = static_cast<int>(std::round(ratio * 100.0));
    std::string label = "SoC " + std::to_string(percent) + "%";
    draw_centered_text(label, x, y + 20.0f, 11, sf::Color(210, 220, 235));
}

void App::draw_centered_text(const std::string& str, float x, float y,
                             unsigned int size, sf::Color color) {
    sf::Text text(font, str, size);
    text.setFillColor(color);
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({std::round(bounds.position.x + bounds.size.x / 2.0f),
                    std::round(bounds.position.y + bounds.size.y / 2.0f)});
    text.setPosition({std::round(x), std::round(y)});
    window.draw(text);
}

void App::draw_hud() {
    // Top banner background
    sf::RectangleShape bar({1000.0f, 84.0f});
    bar.setPosition({0.0f, 0.0f});
    bar.setFillColor(sf::Color(35, 41, 54));
    window.draw(bar);

    sf::RectangleShape border({1000.0f, 2.0f});
    border.setPosition({0.0f, 84.0f});
    border.setFillColor(sf::Color(65, 75, 95));
    window.draw(border);

    // Line 1: day/hour, active strategy, playback status
    std::string state = hud.paused ? "PAUSE" : "EN COURS";
    std::ostringstream line1;
    line1 << format_day_hour()
          << "   |   Strategie : " << hud.strategy_name
          << "   |   [" << state << " - " << hud.steps_per_second << " pas/s]";

    sf::Text text1(font, line1.str(), 17);
    text1.setFillColor(sf::Color(240, 244, 250));
    text1.setPosition({18.0f, 14.0f});
    window.draw(text1);

    // Line 2: total production, demand, shed power, curtailed power
    std::ostringstream line2;
    line2 << "Prod : " << format_number(hud.total_production.get_value()) << " MW"
          << "   |   Demande : " << format_number(hud.total_demand.get_value()) << " MW"
          << "   |   Delestee : " << format_number(hud.shed_power.get_value()) << " MW"
          << "   |   Ecretee : " << format_number(hud.curtailed_power.get_value()) << " MW";

    sf::Text text2(font, line2.str(), 16);
    text2.setFillColor(sf::Color(185, 200, 220));
    text2.setPosition({18.0f, 48.0f});
    window.draw(text2);
}

void App::draw_side_panel() {
    sf::RectangleShape panel({275.0f, 570.0f});
    panel.setPosition({725.0f, 86.0f});
    panel.setFillColor(sf::Color(30, 35, 46));
    window.draw(panel);

    sf::RectangleShape divider({2.0f, 570.0f});
    divider.setPosition({725.0f, 86.0f});
    divider.setFillColor(sf::Color(65, 75, 95));
    window.draw(divider);

    sf::Text title(font, "Details du noeud", 18);
    title.setFillColor(sf::Color(130, 190, 255));
    title.setPosition({742.0f, 102.0f});
    window.draw(title);

    sf::Text hint(font, "Cliquez sur un noeud\nou appuyez sur Tab.", 15);
    hint.setFillColor(sf::Color(170, 180, 195));
    hint.setPosition({742.0f, 142.0f});
    window.draw(hint);
}

void App::draw_bottom_bar() {
    sf::RectangleShape bar({1000.0f, 44.0f});
    bar.setPosition({0.0f, 656.0f});
    bar.setFillColor(sf::Color(35, 41, 54));
    window.draw(bar);

    sf::RectangleShape border({1000.0f, 2.0f});
    border.setPosition({0.0f, 656.0f});
    border.setFillColor(sf::Color(65, 75, 95));
    window.draw(border);

    sf::Text help(
        font,
        "[Espace] Pause   [Haut/Bas] Vitesse   [1/2/3 ou S] Strategie   [Clic/Tab] Details   [R] Relancer   [Echap] Quitter",
        14
    );
    help.setFillColor(sf::Color(175, 188, 205));
    help.setPosition({18.0f, 669.0f});
    window.draw(help);
}

sf::Color App::get_line_color(double ratio) const {
    if (ratio > 1.0) {
        return sf::Color(235, 65, 65);
    }
    if (ratio >= 0.8) {
        return sf::Color(245, 165, 45);
    }
    return sf::Color(70, 200, 110);
}

std::string App::format_day_hour() const {
    const char* days[] = {"Lun", "Mar", "Mer", "Jeu", "Ven", "Sam", "Dim"};
    int day_idx = (hud.day >= 0 && hud.day < 7) ? hud.day : 0;

    std::ostringstream out;
    out << days[day_idx] << " ";
    if (hud.hour < 10) {
        out << "0";
    }
    out << hud.hour << "h";
    return out.str();
}

std::string App::format_number(double value) const {
    std::ostringstream out;
    out << std::fixed << std::setprecision(1) << value;
    return out.str();
}

}
