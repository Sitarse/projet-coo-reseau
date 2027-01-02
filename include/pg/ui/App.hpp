#pragma once

#include "pg/core/DynamicArray.hpp"
#include "pg/core/Quantity.hpp"
#include "pg/model/Grid.hpp"
#include "pg/model/Storage.hpp"
#include "pg/ui/TreeLayout.hpp"

#include <SFML/Graphics.hpp>
#include <string>

namespace pg {

/** @brief Values displayed in the top HUD bar of the SFML window. */
struct HudInfo {
    int day = 0; ///< Day of week (0 = Monday, 6 = Sunday).
    int hour = 0; ///< Hour of day (0 to 23).
    std::string strategy_name = "S1 - Economique"; ///< Active dispatch strategy name.
    Power total_production; ///< Total injected production (MW).
    Power total_demand; ///< Total consumer demand (MW).
    Power shed_power; ///< Total shed power (MW).
    Power curtailed_power; ///< Total curtailed renewable power (MW).
    bool paused = true; ///< True when simulation is paused.
    double steps_per_second = 1.0; ///< Current playback speed.
};

/** @brief Main SFML 3 window (1000x700) handling the interface and user controls. */
class App {
private:
    const Grid& grid; ///< Reference to the electrical grid to draw.
    DynamicArray<NodePosition> positions; ///< Screen position of each node.
    sf::RenderWindow window; ///< Main 1000x700 SFML window.
    sf::Font font; ///< Font used for all sf::Text labels.
    HudInfo hud; ///< Current summary values shown in the HUD.
    int strategy_index = 0; ///< Active strategy index (0 = S1, 1 = S2, 2 = S3).

    bool load_font();
    void handle_events();
    void draw();
    void draw_legend();
    void draw_lines();
    void draw_nodes();
    void draw_node_shape(const Node* node, float x, float y);
    void draw_battery_gauge(const Storage* storage, float x, float y);
    void draw_centered_text(const std::string& text, float x, float y,
                            unsigned int size, sf::Color color);
    void draw_hud();
    void draw_side_panel();
    void draw_bottom_bar();

    sf::Color get_line_color(double ratio) const;
    std::string format_day_hour() const;
    std::string format_number(double value) const;

public:
    /**
     * @brief Creates the 1000x700 SFML window, loads the font and computes the tree layout.
     *
     * @param grid Validated grid to display.
     * @throws std::runtime_error If no readable font file is found.
     */
    explicit App(const Grid& grid);

    /** @brief Runs the SFML main loop until the window is closed. */
    void run();
};

}
