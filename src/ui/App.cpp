#include "pg/ui/App.hpp"

#include <iomanip>
#include <optional>
#include <sstream>
#include <stdexcept>

namespace pg {

App::App()
    : window(sf::VideoMode({1000u, 700u}), "PowerGrid Simulator") {
    window.setFramerateLimit(60);

    if (!load_font()) {
        throw std::runtime_error("Cannot load a font (put a .ttf file in assets/font.ttf)");
    }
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

    draw_hud();
    draw_side_panel();
    draw_bottom_bar();

    window.display();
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
